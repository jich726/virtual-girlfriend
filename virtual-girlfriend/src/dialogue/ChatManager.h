#ifndef CHATMANAGER_H
#define CHATMANAGER_H

#include <QObject>
#include <QString>
#include "Types.h"

namespace VG {

// 前置声明
class LLMEngine;
class LLMEngineAPI;
class TTSEngine;
class PromptTemplate;

/**
 * @brief 对话管理器
 * 管理对话流程和情绪感知的回复生成
 */
class ChatManager : public QObject {
    Q_OBJECT

public:
    explicit ChatManager(LLMEngine* llm, TTSEngine* tts, QObject* parent = nullptr);
    ~ChatManager();

    // 设置API引擎
    void setAPIEngine(LLMEngineAPI* apiEngine) { m_apiEngine = apiEngine; }
    void setUseAPI(bool useAPI) { m_useAPI = useAPI; }

    // 生成回复
    QString generateResponse(EmotionType emotion, const QString& userInput);

    // 流式生成并自动朗读
    void generateAndSpeak(EmotionType emotion, const QString& userInput);

    // 清空对话历史
    void clearHistory();

    // 获取对话上下文
    const ChatContext& getContext() const { return m_context; }

    // 设置用户名和女友名
    void setUserName(const QString& name) { m_context.userName = name; }
    void setGirlName(const QString& name) { m_context.girlName = name; }

signals:
    void responseGenerated(const QString& response);
    void responseStarted(const QString& partialResponse);
    void responseFinished(const QString& fullResponse);

private:
    // 加载情绪对应的提示词模板
    QString loadPromptTemplate(EmotionType emotion);

    // 构建完整提示
    QString buildPrompt(EmotionType emotion, const QString& userInput);

    // 添加到历史
    void addToHistory(const QString& userMsg, const QString& assistantMsg);

private:
    LLMEngine* m_llm;
    LLMEngineAPI* m_apiEngine;
    TTSEngine* m_tts;
    PromptTemplate* m_promptTemplate;
    ChatContext m_context;
    bool m_useAPI;
};

} // namespace VG

#endif // CHATMANAGER_H
