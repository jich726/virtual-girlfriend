#include "Application.h"
#include "EventBus.h"
#include "Config.h"
#include "LLMEngine.h"
#include "LLMEngineAPI.h"
#include "ChatManager.h"
// #include "TTSEngine.h"  // 语音功能未实现
#include "../ui/MainWindow.h"
#include "../ui/ChatWidget.h"
#include "../ui/ControlPanel.h"
#include <QDebug>
#include <QtConcurrent>
#include <QFuture>

namespace VG {

Application* Application::s_instance = nullptr;

Application::Application(int& argc, char** argv)
    : QApplication(argc, argv)
    , m_eventBus(nullptr)
    , m_config(nullptr)
    , m_live2DRenderer(nullptr)
    , m_emotionRecognizer(nullptr)
    , m_chatManager(nullptr)
    , m_asrEngine(nullptr)
    , m_ttsEngine(nullptr)
    , m_mainWindow(nullptr)
{
    s_instance = this;
}

Application::~Application()
{
    cleanup();
}

Application* Application::instance()
{
    return s_instance;
}

bool Application::initialize()
{
    qInfo() << "Initializing Virtual Girlfriend...";

    // 1. 初始化核心组件
    if (!initializeConfig()) {
        qCritical() << "Failed to initialize config!";
        return false;
    }

    m_eventBus = QSharedPointer<EventBus>(new EventBus(this));

    // 2. 初始化UI（必需）
    if (!initializeUI()) {
        qCritical() << "Failed to initialize UI!";
        return false;
    }

    // 3. 初始化对话系统（重要！）
    if (!initializeDialogue()) {
        qWarning() << "Failed to initialize dialogue system, but continuing...";
        qWarning() << "AI chat will not be available. Check llm_debug.log for details.";
        // 不要返回false，让GUI仍然能显示
    }

    // 4. 其他模块暂时跳过
    qInfo() << "Live2D and Emotion modules skipped for now";

    // 5. 连接信号槽
    connectSignals();

    qInfo() << "Basic initialization complete!";
    return true;
}

void Application::cleanup()
{
    qInfo() << "Cleaning up...";

    // if (m_emotionRecognizer && m_emotionRecognizer->isRunning()) {  // 表情识别未实现
    //     m_emotionRecognizer->stop();
    // }

    // if (m_asrEngine && m_asrEngine->isListening()) {  // 语音识别未实现
    //     m_asrEngine->stopListening();
    // }
}

bool Application::initializeConfig()
{
    qInfo() << "Loading configuration...";
    m_config = QSharedPointer<Config>(new Config(this));

    if (!m_config->load("config.json")) {
        qWarning() << "Failed to load config.json, using defaults";
    }

    return true;
}

bool Application::initializeLive2D()
{
    qInfo() << "Live2D initialization skipped for now";
    return true;
}

bool Application::initializeEmotion()
{
    qInfo() << "Emotion recognition initialization skipped for now";
    return true;
}

bool Application::initializeDialogue()
{
    qInfo() << "Initializing dialogue system...";

    // 检查是否使用API模式
    if (m_config->llm.useAPI) {
        qInfo() << "Using API-based LLM engine";

        auto* apiEngine = new LLMEngineAPI(this);

        // 确定API类型
        LLMEngineAPI::APIType apiType;
        if (m_config->llm.apiType == "openai") {
            apiType = LLMEngineAPI::APIType::OpenAI;
        } else if (m_config->llm.apiType == "zhipu") {
            apiType = LLMEngineAPI::APIType::ZhipuAI;
        } else {
            apiType = LLMEngineAPI::APIType::Claude;
        }

        if (!apiEngine->initialize(apiType, m_config->llm.apiKey)) {
            qCritical() << "Failed to initialize API LLM engine!";
            qCritical() << "Please check your API key in config.json";
            delete apiEngine;
            return false;
        }

        // 设置API参数
        apiEngine->setModel(m_config->llm.apiModel);
        apiEngine->setTemperature(m_config->llm.temperature);
        apiEngine->setMaxTokens(m_config->llm.maxTokens);

        // 创建对话管理器（使用API引擎）
        auto* chatManager = new ChatManager(nullptr, nullptr, this);
        chatManager->setAPIEngine(apiEngine);
        chatManager->setUseAPI(true);

        m_chatManager = QSharedPointer<ChatManager>(chatManager);
        m_apiEngine = QSharedPointer<LLMEngineAPI>(apiEngine);

        qInfo() << "API LLM engine initialized with model:" << m_config->llm.apiModel;

    } else {
        qInfo() << "Using local LLM model";

        // 创建本地LLM引擎
        auto* llmEngine = new LLMEngine(this);

        qInfo() << "Loading LLM model:" << m_config->llm.modelPath;
        if (!llmEngine->initialize(
            m_config->llm.modelPath,
            m_config->llm.contextLength)) {
            qCritical() << "Failed to initialize LLM engine!";
            delete llmEngine;
            return false;
        }

        // 设置LLM参数
        llmEngine->setTemperature(m_config->llm.temperature);
        llmEngine->setTopP(m_config->llm.topP);
        llmEngine->setNThreads(m_config->llm.nThreads);

        // 创建对话管理器
        m_llmEngine = QSharedPointer<LLMEngine>(llmEngine);
        m_chatManager = QSharedPointer<ChatManager>(new ChatManager(llmEngine, nullptr, this));

        qInfo() << "Local LLM engine initialized";
    }

    // 创建TTS引擎（暂时空实现）
    // auto* ttsEngine = new TTSEngine(this);  // 语音功能未实现
    // if (m_config->voice.ttsEnabled) {
    //     // TODO: 初始化TTS
    //     qWarning() << "TTS initialization not yet implemented";
    // }

    qInfo() << "Dialogue system initialized";
    return true;
}

bool Application::initializeVoice()
{
    qInfo() << "Voice engines initialization skipped for now";
    return true;
}

bool Application::initializeUI()
{
    qInfo() << "Initializing user interface...";

    m_mainWindow = new MainWindow();
    m_mainWindow->resize(1280, 720);
    m_mainWindow->setWindowTitle("Virtual Girlfriend - 小Q");

    qInfo() << "UI initialized";
    return true;
}

void Application::connectSignals()
{
    qInfo() << "Connecting signals...";

    // 连接聊天窗口消息发送到对话管理器
    if (m_mainWindow && m_chatManager) {
        // MainWindow发射的信号需要连接到ChatManager
        connect(m_mainWindow, &MainWindow::userMessage,
                m_chatManager.data(), [this](const QString& message) {
                    qInfo() << "User:" << message;

                    // 在后台线程生成回复，避免阻塞UI
                    QFuture<QString> future = QtConcurrent::run([this, message]() {
                        return m_chatManager->generateResponse(EmotionType::Neutral, message);
                    });

                    // 使用QFutureWatcher在完成时更新UI
                    auto* watcher = new QFutureWatcher<QString>(this);
                    connect(watcher, &QFutureWatcher<QString>::finished, this, [this, watcher, message]() {
                        QString response = watcher->result();
                        qInfo() << "Assistant:" << response;

                        // 添加助手回复到聊天窗口（在主线程）
                        if (m_mainWindow) {
                            m_mainWindow->addAssistantMessage(response);
                        }

                        watcher->deleteLater();
                    });

                    watcher->setFuture(future);
                });
    }

    // 如果LLM有token生成信号，可以连接到UI更新（可选）
    if (m_llmEngine && m_mainWindow) {
        // TODO: 实现流式显示
    }

    qInfo() << "Signals connected";
}

} // namespace VG
