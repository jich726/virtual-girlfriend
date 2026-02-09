#include "LLMEngine.h"
#include "llama.h"
#include "ggml-backend.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QMutexLocker>
#include <cmath>
#include <vector>

namespace VG {

// File logging helper
static void logToFile(const QString& message) {
    QFile file("llm_debug.log");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << message << "\n";
        file.close();
    }
}

// 辅助函数：添加token到batch
inline void batch_add_token(llama_batch& batch, llama_token id, llama_pos pos, llama_seq_id seq_id, bool logits) {
    batch.token[batch.n_tokens] = id;
    batch.pos[batch.n_tokens] = pos;
    batch.n_seq_id[batch.n_tokens] = 1;
    batch.seq_id[batch.n_tokens][0] = seq_id;
    batch.logits[batch.n_tokens] = logits;
    batch.n_tokens++;
}

// 辅助函数：token转文本
inline QString tokenToText(const llama_model* model, llama_token id) {
    const llama_vocab* vocab = llama_model_get_vocab(model);
    const char* text = llama_vocab_get_text(vocab, id);
    return QString::fromUtf8(text);
}

LLMEngine::LLMEngine(QObject* parent)
    : QObject(parent)
    , m_model(nullptr)
    , m_ctx(nullptr)
    , m_sampler(nullptr)
    , m_shouldStop(0)
    , m_generating(false)
    , m_initialized(false)
    , m_temperature(DEFAULT_TEMPERATURE)
    , m_topP(DEFAULT_TOP_P)
    , m_nThreads(4)
    , m_contextLength(DEFAULT_CONTEXT_LENGTH)
{
}

LLMEngine::~LLMEngine()
{
    if (m_sampler) {
        llama_sampler_free(m_sampler);
        m_sampler = nullptr;
    }
    if (m_ctx) {
        llama_free(m_ctx);
        m_ctx = nullptr;
    }
    if (m_model) {
        llama_model_free(m_model);
        m_model = nullptr;
    }
    llama_backend_free();
}

bool LLMEngine::initialize(const QString& modelPath, int contextLength)
{
    QMutexLocker locker(&m_mutex);

    logToFile("=== LLM Engine Initialize Start ===");

    m_contextLength = contextLength;
    m_modelPath = modelPath;

    qInfo() << "Initializing LLM engine...";
    logToFile("Initializing LLM engine...");
    qInfo() << "Model path:" << modelPath;
    logToFile("Model path: " + modelPath);
    qInfo() << "Context length:" << contextLength;
    logToFile("Context length: " + QString::number(contextLength));

    // 检查模型文件是否存在
    if (!QFile::exists(modelPath)) {
        qCritical() << "Model file not found:" << modelPath;
        logToFile("ERROR: Model file not found: " + modelPath);
        return false;
    }
    logToFile("Model file exists: OK");

    // 初始化llama backend
    llama_backend_init();
    logToFile("llama_backend_init: OK");

    // 加载所有backends（包括CPU backend）
    ggml_backend_load_all();
    logToFile("ggml_backend_load_all: OK");

    // 模型参数 - 使用新的默认参数API
    llama_model_params model_params = llama_model_default_params();
    model_params.n_gpu_layers = 0;  // 强制CPU模式

    // 加载模型
    qInfo() << "Loading model...";
    logToFile("Loading model...");
    m_model = llama_model_load_from_file(modelPath.toUtf8().constData(), model_params);

    if (!m_model) {
        qCritical() << "Failed to load model!";
        logToFile("ERROR: Failed to load model!");
        llama_backend_free();
        return false;
    }

    qInfo() << "Model loaded successfully!";
    logToFile("Model loaded successfully!");

    const llama_vocab* vocab = llama_model_get_vocab(m_model);
    qInfo() << "Vocab size:" << llama_vocab_n_tokens(vocab);

    // 上下文参数 - 使用新的默认参数API
    llama_context_params ctx_params = llama_context_default_params();
    ctx_params.n_ctx = contextLength;
    ctx_params.n_threads = m_nThreads;

    // 创建上下文 - 使用新API
    m_ctx = llama_init_from_model(m_model, ctx_params);
    if (!m_ctx) {
        qCritical() << "Failed to create context!";
        llama_model_free(m_model);
        m_model = nullptr;
        llama_backend_free();
        return false;
    }

    // 创建sampler chain
    llama_sampler_chain_params sparams = llama_sampler_chain_default_params();
    m_sampler = llama_sampler_chain_init(sparams);

    // 添加采样器 - 顺序很重要！
    // 1. 过滤采样器
    llama_sampler_chain_add(m_sampler, llama_sampler_init_top_k(40));
    llama_sampler_chain_add(m_sampler, llama_sampler_init_top_p(m_topP, 1));
    llama_sampler_chain_add(m_sampler, llama_sampler_init_temp(m_temperature));

    // 2. 最后添加dist sampler来实际选择token（必需！）
    llama_sampler_chain_add(m_sampler, llama_sampler_init_dist(std::time(nullptr)));

    // 设置sampler
    llama_set_sampler(m_ctx, 0, m_sampler);

    m_initialized = true;
    qInfo() << "LLM engine initialized successfully!";
    logToFile("=== LLM Engine Initialize SUCCESS ===");

    return true;
}

QString LLMEngine::generate(const QString& prompt, const QString& stopToken)
{
    if (!m_initialized) {
        qWarning() << "LLM engine not initialized!";
        return "（引擎未初始化）";
    }

    QMutexLocker locker(&m_mutex);

    m_generating = true;
    m_shouldStop = 0;

    QString result = doInference(prompt, stopToken);

    m_generating = false;

    return result;
}

void LLMEngine::generateStream(const QString& prompt, const QString& stopToken)
{
    if (!m_initialized) {
        qWarning() << "LLM engine not initialized!";
        return;
    }

    // 在实际实现中，这应该在一个单独的线程中运行
    // 现在简化处理，直接调用generate
    QString fullResponse = generate(prompt, stopToken);
    emit generationCompleted(fullResponse);
}

void LLMEngine::stopGeneration()
{
    m_shouldStop = 1;
}

QString LLMEngine::doInference(const QString& prompt, const QString& stopToken)
{
    logToFile("=== doInference START ===");
    logToFile("Prompt length: " + QString::number(prompt.length()));

    const llama_vocab* vocab = llama_model_get_vocab(m_model);
    if (!vocab) {
        logToFile("ERROR: vocab is NULL!");
        return QString();
    }
    logToFile("vocab is OK");

    // 将prompt转换为tokens - 使用新版API
    // 预分配足够大的buffer（2倍prompt长度应该够了）
    std::vector<llama_token> tokens(prompt.length() * 2);

    QByteArray promptUtf8 = prompt.toUtf8();
    const char* promptData = promptUtf8.constData();
    int promptLen = promptUtf8.size();

    logToFile("Prompt UTF8 size: " + QString::number(promptLen));
    logToFile("Prompt first 100 chars: " + QString::fromUtf8(promptData, qMin(100, promptLen)));

    // 直接tokenize到预分配的buffer
    logToFile("Calling llama_tokenize with buffer size: " + QString::number(tokens.size()));
    int n_tokens = llama_tokenize(vocab, promptData, promptLen, tokens.data(), tokens.size(), true, true);

    logToFile("llama_tokenize returned: " + QString::number(n_tokens));

    if (n_tokens < 0) {
        // buffer太小，负数的绝对值是所需大小
        int required_size = -n_tokens;
        logToFile("Buffer too small, required: " + QString::number(required_size));
        tokens.resize(required_size);

        logToFile("Retrying llama_tokenize with larger buffer...");
        n_tokens = llama_tokenize(vocab, promptData, promptLen, tokens.data(), tokens.size(), true, true);
        logToFile("llama_tokenize returned: " + QString::number(n_tokens));
    }

    if (n_tokens < 0) {
        logToFile("ERROR: Still failed after resize, returned: " + QString::number(n_tokens));
        qWarning() << "Failed to tokenize prompt";
        return QString();
    }

    // resize到实际使用的token数
    tokens.resize(n_tokens);

    qInfo() << "Prompt tokens:" << tokens.size();
    logToFile("Successfully tokenized " + QString::number(tokens.size()) + " tokens");

    // 创建batch
    llama_batch batch = llama_batch_init(tokens.size(), 0, 1);

    // 填充batch - 手动设置每个字段
    for (size_t i = 0; i < tokens.size(); i++) {
        batch.token[i] = tokens[i];
        batch.pos[i] = i;
        batch.n_seq_id[i] = 1;
        batch.seq_id[i][0] = 0;
        batch.logits[i] = false;
    }
    batch.n_tokens = tokens.size();

    // 最后一个token需要logits用于生成
    batch.logits[tokens.size() - 1] = true;

    // 解码prompt
    if (llama_decode(m_ctx, batch) < 0) {
        qCritical() << "Failed to decode prompt";
        llama_batch_free(batch);
        return QString();
    }

    // 释放prompt batch
    llama_batch_free(batch);

    QString result;
    const int max_tokens = 128;  // 最大生成token数（优化速度）
    int n_cur = tokens.size();  // 当前token位置 = prompt的token数量

    logToFile("Starting generation loop, n_cur=" + QString::number(n_cur));

    // 生成循环
    for (int i = 0; i < max_tokens; i++) {
        if (m_shouldStop) {
            qInfo() << "Generation stopped by user";
            break;
        }

        // 采样下一个token - 使用-1表示从最近的位置采样
        logToFile("Sampling token...");
        llama_token id = llama_sampler_sample(m_sampler, m_ctx, -1);
        logToFile("Sampled token id: " + QString::number(id));

        // 检查EOS
        if (id == llama_vocab_eos(vocab)) {
            logToFile("Got EOS token");
            break;
        }

        // 转换为文字 - 使用llama_token_to_piece（正确的方法）
        char buf[256];
        int n = llama_token_to_piece(vocab, id, buf, sizeof(buf), 0, true);
        if (n > 0) {
            QString piece = QString::fromUtf8(buf, n);
            result += piece;
            logToFile("Generated text: " + piece);

            // 检查停止词
            if (!stopToken.isEmpty() && result.contains(stopToken)) {
                int index = result.indexOf(stopToken);
                result = result.left(index);
                logToFile("Found stop token, breaking");
                break;
            }

            // 发送token生成信号
            emit tokenGenerated(piece);
        }

        // 检查是否完成
        if (llama_vocab_is_eog(vocab, id)) {
            logToFile("Got EOG token");
            break;
        }

        // 准备下一个batch - 使用llama_batch_get_one
        llama_batch new_batch = llama_batch_get_one(&id, 1);
        n_cur++;

        if (llama_decode(m_ctx, new_batch) < 0) {
            qWarning() << "Failed to decode token";
            break;
        }

        // 注意：llama_batch_get_one返回的是静态batch，不需要free
    }

    // 重置sampler
    llama_sampler_reset(m_sampler);

    qInfo() << "Generated" << result.length() << "characters";

    return result;
}

} // namespace VG
