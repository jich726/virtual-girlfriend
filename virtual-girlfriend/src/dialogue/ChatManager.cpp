#include "ChatManager.h"
#include "PromptTemplate.h"
#include "LLMEngine.h"
#include "LLMEngineAPI.h"
// #include "TTSEngine.h"  // 语音功能未实现
#include <QFile>
#include <QTextStream>
#include <QDebug>

namespace VG {

// File logging helper
static void logChatToFile(const QString& message) {
    QFile file("chat_debug.log");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << message << "\n";
        file.close();
    }
}

ChatManager::ChatManager(LLMEngine* llm, TTSEngine* tts, QObject* parent)
    : QObject(parent)
    , m_llm(llm)
    , m_apiEngine(nullptr)
    , m_tts(tts)
    , m_promptTemplate(nullptr)
    , m_useAPI(false)
{
    m_promptTemplate = new PromptTemplate(this);
    m_context.girlName = "小Q";
    logChatToFile("ChatManager created");
}

ChatManager::~ChatManager()
{
}

QString ChatManager::generateResponse(EmotionType emotion, const QString& userInput)
{
    logChatToFile("=== generateResponse called ===");
    logChatToFile("User input: " + userInput);

    // 1. 根据情绪加载提示词
    QString systemPrompt = loadPromptTemplate(emotion);

    // 2. 构建完整提示
    QString fullPrompt = buildPrompt(emotion, userInput);
    logChatToFile("Full prompt length: " + QString::number(fullPrompt.length()));

    // 3. LLM推理 - 根据配置选择API或本地模型
    logChatToFile("Calling LLM generate...");
    QString response;

    if (m_useAPI && m_apiEngine) {
        logChatToFile("Using API engine");
        response = m_apiEngine->generate(fullPrompt);
    } else if (m_llm) {
        logChatToFile("Using local LLM engine");
        response = m_llm->generate(fullPrompt);
    } else {
        response = "（LLM未初始化）";
    }

    logChatToFile("LLM response: " + response);

    // 4. 更新历史
    addToHistory(userInput, response);

    emit responseGenerated(response);

    return response;
}

void ChatManager::generateAndSpeak(EmotionType emotion, const QString& userInput)
{
    QString response = generateResponse(emotion, userInput);

    // if (m_tts) {  // 语音功能未实现
    //     m_tts->speak(response, emotion);
    // }
    Q_UNUSED(emotion);  // 暂时不使用
}

void ChatManager::clearHistory()
{
    m_context.history.clear();
}

QString ChatManager::loadPromptTemplate(EmotionType emotion)
{
    if (m_promptTemplate) {
        return m_promptTemplate->getTemplate(emotion);
    }
    return QString();
}

QString ChatManager::buildPrompt(EmotionType emotion, const QString& userInput)
{
    QString systemPrompt = loadPromptTemplate(emotion);
    QString history = m_context.formatHistory();

    return systemPrompt + "\n" + history + "\n哥哥：" + userInput + "\n" + m_context.girlName + "：";
}

void ChatManager::addToHistory(const QString& userMsg, const QString& assistantMsg)
{
    m_context.addToHistory(userMsg, assistantMsg);
}

} // namespace VG
