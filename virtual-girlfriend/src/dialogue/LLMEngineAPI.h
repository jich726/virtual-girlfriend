#ifndef LLMENGINEAPI_H
#define LLMENGINEAPI_H

#include <QObject>
#include <QString>
#include <QMutex>
#include <QAtomicInt>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "Types.h"

namespace VG {

/**
 * @brief 基于云端API的LLM推理引擎
 * 支持Claude、OpenAI等API
 */
class LLMEngineAPI : public QObject {
    Q_OBJECT

public:
    enum class APIType {
        Claude,
        OpenAI,
        ZhipuAI  // 智谱AI
    };

    explicit LLMEngineAPI(QObject* parent = nullptr);
    ~LLMEngineAPI();

    // 初始化API（设置API key和类型）
    bool initialize(APIType type, const QString& apiKey);

    // 生成回复
    QString generate(const QString& prompt, const QString& stopToken = "哥哥：");

    // 流式生成（逐token返回）
    void generateStream(const QString& prompt, const QString& stopToken = "哥哥：");

    // 停止生成
    void stopGeneration();

    // 是否正在生成
    bool isGenerating() const { return m_generating; }

    // 模型配置
    void setModel(const QString& model) { m_model = model; }
    void setTemperature(float temp) { m_temperature = temp; }
    void setMaxTokens(int tokens) { m_maxTokens = tokens; }

    bool isInitialized() const { return m_initialized; }

signals:
    void tokenGenerated(const QString& token);
    void generationCompleted(const QString& fullResponse);
    void error(const QString& message);

private:
    // 构建Claude API请求
    QJsonObject buildClaudeRequest(const QString& prompt) const;

    // 构建OpenAI API请求
    QJsonObject buildOpenAIRequest(const QString& prompt) const;

    // 构建智谱AI API请求
    QJsonObject buildZhipuAIRequest(const QString& prompt) const;

    // 发送HTTP请求并等待响应
    QString sendRequest(const QJsonObject& requestBody);

    // 获取API URL
    QString getApiUrl() const;

    // 获取请求头
    QNetworkRequest buildRequest() const;

    // 生成智谱AI的JWT token
    QString generateZhipuJWT() const;

private:
    APIType m_apiType;
    QString m_apiKey;
    QString m_model;  // 如 "claude-3-5-sonnet-20241022" 或 "gpt-4"
    QNetworkAccessManager* m_networkManager;
    QMutex m_mutex;
    QAtomicInt m_shouldStop;
    bool m_generating;
    bool m_initialized;

    // 生成参数
    float m_temperature;
    int m_maxTokens;
};

} // namespace VG

#endif // LLMENGINEAPI_H
