#ifndef APPLICATION_H
#define APPLICATION_H

#include <QApplication>
#include <QSharedPointer>
#include "Types.h"

namespace VG {

// 前置声明
class EventBus;
class Config;
class Live2DRenderer;
class EmotionRecognizer;
class LLMEngine;
class LLMEngineAPI;
class ChatManager;
class ASREngine;
class TTSEngine;
class MainWindow;

/**
 * @brief 主应用程序类
 * 管理所有核心模块的生命周期和初始化
 */
class Application : public QApplication {
    Q_OBJECT

public:
    Application(int& argc, char** argv);
    ~Application();

    // 单例访问
    static Application* instance();

    // 模块访问器
    QSharedPointer<EventBus> eventBus() const { return m_eventBus; }
    QSharedPointer<Config> config() const { return m_config; }
    QSharedPointer<Live2DRenderer> live2DRenderer() const { return m_live2DRenderer; }
    QSharedPointer<EmotionRecognizer> emotionRecognizer() const { return m_emotionRecognizer; }
    QSharedPointer<LLMEngine> llmEngine() const { return m_llmEngine; }
    QSharedPointer<ChatManager> chatManager() const { return m_chatManager; }
    QSharedPointer<ASREngine> asrEngine() const { return m_asrEngine; }
    QSharedPointer<TTSEngine> ttsEngine() const { return m_ttsEngine; }
    MainWindow* mainWindow() const { return m_mainWindow; }

    // 初始化所有模块
    bool initialize();

    // 清理所有模块
    void cleanup();

private:
    // 初始化各个模块
    bool initializeConfig();
    bool initializeLive2D();
    bool initializeEmotion();
    bool initializeDialogue();
    bool initializeVoice();
    bool initializeUI();

    // 连接信号槽
    void connectSignals();

private:
    static Application* s_instance;

    QSharedPointer<EventBus> m_eventBus;
    QSharedPointer<Config> m_config;
    QSharedPointer<Live2DRenderer> m_live2DRenderer;
    QSharedPointer<EmotionRecognizer> m_emotionRecognizer;
    QSharedPointer<LLMEngine> m_llmEngine;
    QSharedPointer<LLMEngineAPI> m_apiEngine;
    QSharedPointer<ChatManager> m_chatManager;
    QSharedPointer<ASREngine> m_asrEngine;
    QSharedPointer<TTSEngine> m_ttsEngine;
    MainWindow* m_mainWindow;
};

} // namespace VG

#endif // APPLICATION_H
