#ifndef LLMENGINE_H
#define LLMENGINE_H

#include <QObject>
#include <QString>
#include <QThread>
#include <QMutex>
#include <QAtomicInt>
#include "Types.h"
#include "Defines.h"

// llama.cpp 前置声明（实际集成时需要替换）
struct llama_model;
struct llama_context;
struct llama_sampler;

namespace VG {

/**
 * @brief LLM推理引擎
 * 使用llama.cpp运行本地大语言模型
 */
class LLMEngine : public QObject {
    Q_OBJECT

public:
    explicit LLMEngine(QObject* parent = nullptr);
    ~LLMEngine();

    // 初始化模型
    bool initialize(const QString& modelPath, int contextLength = DEFAULT_CONTEXT_LENGTH);

    // 生成回复
    QString generate(const QString& prompt, const QString& stopToken = "哥哥：");

    // 流式生成（逐token返回）
    void generateStream(const QString& prompt, const QString& stopToken = "哥哥：");

    // 停止生成
    void stopGeneration();

    // 是否正在生成
    bool isGenerating() const { return m_generating; }

    // 模型配置
    void setTemperature(float temp) { m_temperature = temp; }
    void setTopP(float topP) { m_topP = topP; }
    void setNThreads(int n) { m_nThreads = n; }

signals:
    void tokenGenerated(const QString& token);
    void generationCompleted(const QString& fullResponse);
    void error(const QString& message);

private:
    // 加载GGUF模型
    bool loadModel(const QString& modelPath);

    // 执行推理
    QString doInference(const QString& prompt, const QString& stopToken);

    // 模拟回复生成（仅用于stub实现）
    QString generateMockResponse(const QString& prompt);

private:
    llama_model* m_model;
    llama_context* m_ctx;
    llama_sampler* m_sampler;

    QMutex m_mutex;
    QAtomicInt m_shouldStop;
    bool m_generating;
    bool m_initialized;

    // 生成参数
    float m_temperature;
    float m_topP;
    int m_nThreads;
    int m_contextLength;

    QString m_modelPath;
};

} // namespace VG

#endif // LLMENGINE_H
