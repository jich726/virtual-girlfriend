#include "LLMEngine.h"
#include <QTimer>
#include <QDebug>
#include <QRandomGenerator>

namespace VG {

LLMEngine::LLMEngine(QObject* parent)
    : QObject(parent)
    , m_model(nullptr)
    , m_ctx(nullptr)
    , m_shouldStop(0)
    , m_generating(false)
    , m_initialized(false)
    , m_temperature(0.8f)
    , m_topP(0.9f)
    , m_nThreads(4)
    , m_contextLength(0)
{
}

LLMEngine::~LLMEngine()
{
}

bool LLMEngine::initialize(const QString& modelPath, int contextLength)
{
    m_contextLength = contextLength;
    m_modelPath = modelPath;

    qInfo() << "LLMEngine: Using stub implementation (llama.cpp disabled)";
    qInfo() << "Model path:" << modelPath;

    // 模拟初始化延迟
    QThread::msleep(500);

    m_initialized = true;
    qInfo() << "LLMEngine: Stub initialized successfully";

    return true;
}

QString LLMEngine::generate(const QString& prompt, const QString& stopToken)
{
    Q_UNUSED(stopToken)

    if (!m_initialized) {
        qWarning() << "LLMEngine not initialized!";
        return "（LLM引擎未初始化）";
    }

    m_generating = true;
    qInfo() << "LLMEngine: Generating response for prompt length:" << prompt.length();

    // 模拟推理延迟
    QThread::msleep(1000);

    // 根据用户输入返回预设回复
    QString response = generateMockResponse(prompt);

    qInfo() << "LLMEngine: Generated response:" << response;

    m_generating = false;
    return response;
}

void LLMEngine::generateStream(const QString& prompt, const QString& stopToken)
{
    Q_UNUSED(stopToken)
    // 模拟流式生成
    QString response = generate(prompt);
    emit generationCompleted(response);
}

void LLMEngine::stopGeneration()
{
    qInfo() << "LLMEngine: Stop requested";
    m_shouldStop = 1;
}

bool LLMEngine::loadModel(const QString& modelPath)
{
    Q_UNUSED(modelPath)
    // 模拟实现
    return true;
}

QString LLMEngine::doInference(const QString& prompt, const QString& stopToken)
{
    Q_UNUSED(stopToken)
    return generateMockResponse(prompt);
}

QString LLMEngine::generateMockResponse(const QString& prompt)
{
    // 提取用户输入：从最后的"哥哥："之后到结尾或"小Q："之前
    QString userInput;

    // 查找最后一个"哥哥："标记
    int lastUserIndex = prompt.lastIndexOf("哥哥：");
    if (lastUserIndex >= 0) {
        // 从"哥哥："之后开始
        QString afterUserMark = prompt.mid(lastUserIndex + 3); // 3 = "哥哥："的长度

        // 检查是否有"小Q："标记
        int girlIndex = afterUserMark.indexOf("小Q：");
        if (girlIndex > 0) {
            userInput = afterUserMark.left(girlIndex).trimmed();
        } else {
            // 没有"小Q："，取到结尾
            int newlineIndex = afterUserMark.indexOf('\n');
            if (newlineIndex > 0) {
                userInput = afterUserMark.left(newlineIndex).trimmed();
            } else {
                userInput = afterUserMark.trimmed();
            }
        }
    } else {
        // 如果没有找到"哥哥："标记，尝试其他方式
        // 查找最后的"<|im_start|>user"
        int userTagIndex = prompt.lastIndexOf("<|im_start|>user");
        if (userTagIndex >= 0) {
            QString afterUserTag = prompt.mid(userTagIndex + 15);
            int endTagIndex = afterUserTag.indexOf("<|im_end|>");
            if (endTagIndex > 0) {
                userInput = afterUserTag.left(endTagIndex).trimmed();
            }
        }
    }

    // 如果提取失败，使用整个prompt的后50个字符
    if (userInput.isEmpty()) {
        if (prompt.length() > 50) {
            userInput = prompt.right(50);
        } else {
            userInput = prompt;
        }
    }

    qInfo() << "Extracted user input:" << userInput;

    // 简单的关键词匹配返回预设回复
    QString lowerInput = userInput.toLower();

    if (lowerInput.contains("你好") || lowerInput.contains("hello")) {
        return "你好呀，哥哥！今天过得怎么样？有没有想我呀~";
    }
    else if (lowerInput.contains("开心") || lowerInput.contains("快乐")) {
        return "真的吗？太棒啦！看到你这么开心我也好开心呢~发生什么好事了吗？";
    }
    else if (lowerInput.contains("难过") || lowerInput.contains("伤心") || lowerInput.contains("难过")) {
        return "怎么了哥哥？别难过，我会一直陪着你的。想和我聊聊吗？";
    }
    else if (lowerInput.contains("生气") || lowerInput.contains("愤怒")) {
        return "哥哥别生气，深呼吸~我在这里陪着你，和我说说发生了什么吧";
    }
    else if (lowerInput.contains("喜欢")) {
        return "我也喜欢哥哥呢！你有什么特别感兴趣的事情吗？";
    }
    else if (lowerInput.contains("爱")) {
        return "哥哥我也爱你！你今天想做什么呢？";
    }
    else if (lowerInput.contains("累") || lowerInput.contains("疲惫")) {
        return "哥哥辛苦了~ 要好好休息哦，要不要我陪你聊聊天放松一下？";
    }
    else if (lowerInput.contains("天气")) {
        return "天气怎么样呢？不管天气如何，有我陪着你就好啦~";
    }
    else if (lowerInput.contains("吃饭") || lowerInput.contains("吃")) {
        return "记得按时吃饭哦，身体最重要！哥哥今天想吃什么好吃的？";
    }
    else if (lowerInput.contains("睡觉") || lowerInput.contains("休息")) {
        return "早点休息哦，保持充足的睡眠才能有精神呢~晚安哥哥！";
    }
    else if (lowerInput.contains("名字")) {
        return "我叫小Q，是你的虚拟女友哦！很高兴认识你~";
    }
    else if (lowerInput.contains("谁") && lowerInput.contains("你")) {
        return "我是小Q，你的专属虚拟女友！我会一直陪伴着你的~";
    }
    else if (lowerInput.contains("谢谢")) {
        return "不用谢哥哥，这是我应该做的~ 还有什么我可以帮你的吗？";
    }
    else if (lowerInput.contains("再见")) {
        return "再见哥哥！期待下次和你聊天~";
    }
    else {
        // 默认回复
        QStringList defaultResponses = {
            "嗯嗯，原来如此呢~",
            "真的吗？好有趣！",
            "哥哥想聊些什么呢？",
            "我明白你的意思了~",
            "然后呢？我想听听看！",
            "这样呀，我也这么觉得呢~",
            "哥哥说得对！",
            "嗯嗯，有道理~"
        };

        int index = QRandomGenerator::global()->bounded(defaultResponses.size());
        return defaultResponses[index];
    }
}

} // namespace VG
