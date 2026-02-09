#include "LLMEngineAPI.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QEventLoop>
#include <QTimer>
#include <QDebug>

namespace VG {

LLMEngineAPI::LLMEngineAPI(QObject* parent)
    : QObject(parent)
    , m_apiType(APIType::Claude)
    , m_networkManager(nullptr)
    , m_shouldStop(0)
    , m_generating(false)
    , m_initialized(false)
    , m_temperature(1.0f)
    , m_maxTokens(256)
{
    m_networkManager = new QNetworkAccessManager(this);
}

LLMEngineAPI::~LLMEngineAPI()
{
    if (m_networkManager) {
        delete m_networkManager;
        m_networkManager = nullptr;
    }
}

bool LLMEngineAPI::initialize(APIType type, const QString& apiKey)
{
    QMutexLocker locker(&m_mutex);

    m_apiType = type;
    m_apiKey = apiKey;

    if (apiKey.isEmpty()) {
        qCritical() << "API key is empty!";
        return false;
    }

    // 设置默认模型
    if (type == APIType::Claude) {
        m_model = "claude-3-5-sonnet-20241022";  // Claude 3.5 Sonnet
        qInfo() << "Initialized Claude API engine with model:" << m_model;
    } else if (type == APIType::OpenAI) {
        m_model = "gpt-4o";  // GPT-4o
        qInfo() << "Initialized OpenAI API engine with model:" << m_model;
    } else if (type == APIType::ZhipuAI) {
        m_model = "glm-4-flash";  // 智谱AI GLM-4 Flash
        qInfo() << "Initialized ZhipuAI API engine with model:" << m_model;
    }

    m_initialized = true;
    return true;
}

QString LLMEngineAPI::generate(const QString& prompt, const QString& stopToken)
{
    Q_UNUSED(stopToken);  // Claude API会在stop_sequences中处理

    QMutexLocker locker(&m_mutex);
    m_generating = true;
    m_shouldStop = 0;

    qInfo() << "Sending request to API...";
    qDebug() << "Prompt length:" << prompt.length();

    QJsonObject requestBody;
    if (m_apiType == APIType::Claude) {
        requestBody = buildClaudeRequest(prompt);
    } else if (m_apiType == APIType::ZhipuAI) {
        requestBody = buildZhipuAIRequest(prompt);
    } else {
        requestBody = buildOpenAIRequest(prompt);
    }

    QString response = sendRequest(requestBody);

    m_generating = false;
    return response;
}

void LLMEngineAPI::generateStream(const QString& prompt, const QString& stopToken)
{
    // 流式生成暂不实现，直接调用普通生成
    QString response = generate(prompt, stopToken);
    emit generationCompleted(response);
}

void LLMEngineAPI::stopGeneration()
{
    m_shouldStop = 1;
}

QString LLMEngineAPI::sendRequest(const QJsonObject& requestBody)
{
    QNetworkRequest request = buildRequest();

    // 设置超时
    QTimer timer;
    timer.setSingleShot(true);
    QEventLoop loop;

    QNetworkReply* reply = m_networkManager->post(request, QJsonDocument(requestBody).toJson());

    // 30秒超时
    timer.start(30000);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);

    loop.exec();

    QString result;

    if (timer.isActive()) {
        timer.stop();
        if (reply->error() == QNetworkReply::NoError) {
            QByteArray responseData = reply->readAll();
            QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);

            if (m_apiType == APIType::Claude) {
                // Claude API响应格式
                if (jsonDoc.isObject()) {
                    QJsonObject jsonObj = jsonDoc.object();
                    if (jsonObj.contains("content")) {
                        QJsonArray content = jsonObj["content"].toArray();
                        if (!content.isEmpty() && content[0].isObject()) {
                            result = content[0].toObject()["text"].toString();
                        }
                    }
                }
            } else {
                // OpenAI API响应格式
                if (jsonDoc.isObject()) {
                    QJsonObject jsonObj = jsonDoc.object();
                    if (jsonObj.contains("choices")) {
                        QJsonArray choices = jsonObj["choices"].toArray();
                        if (!choices.isEmpty()) {
                            result = choices[0].toObject()["message"].toObject()["content"].toString();
                        }
                    }
                }
            }

            qInfo() << "API response received, length:" << result.length();
            qDebug() << "Response:" << result;

            // 检查是否有错误
            if (jsonDoc.isObject() && jsonDoc.object().contains("error")) {
                QJsonObject errorObj = jsonDoc.object()["error"].toObject();
                QString errorMsg = errorObj["message"].toString();
                qCritical() << "API Error:" << errorMsg;
                emit error(errorMsg);
                return "API错误: " + errorMsg;
            }
        } else {
            QString errorStr = reply->errorString();
            QByteArray responseData = reply->readAll();
            qCritical() << "Network error:" << errorStr;
            qCritical() << "Response code:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            qCritical() << "Response body:" << QString::fromUtf8(responseData);
            emit error("网络错误: " + errorStr);
            result = "网络错误: " + errorStr;
        }
    } else {
        reply->abort();
        qCritical() << "Request timeout";
        emit error("请求超时");
        result = "请求超时，请检查网络连接";
    }

    reply->deleteLater();
    return result;
}

QJsonObject LLMEngineAPI::buildClaudeRequest(const QString& prompt) const
{
    QJsonObject request;
    request["model"] = m_model;
    request["max_tokens"] = m_maxTokens;

    // Claude API使用messages格式
    QJsonArray messages;

    // 将prompt转换为messages格式
    // 简单处理：将整个prompt作为user message
    QJsonObject userMessage;
    userMessage["role"] = "user";
    userMessage["content"] = prompt;
    messages.append(userMessage);

    request["messages"] = messages;

    // 设置停止序列
    QJsonArray stopSequences;
    stopSequences.append("\n哥哥：");
    request["stop_sequences"] = stopSequences;

    return request;
}

QJsonObject LLMEngineAPI::buildOpenAIRequest(const QString& prompt) const
{
    QJsonObject request;
    request["model"] = m_model;
    request["max_tokens"] = m_maxTokens;

    // OpenAI API使用messages格式
    QJsonArray messages;

    QJsonObject userMessage;
    userMessage["role"] = "user";
    userMessage["content"] = prompt;
    messages.append(userMessage);

    request["messages"] = messages;

    // 设置停止序列
    QJsonArray stop;
    stop.append("\n哥哥：");
    request["stop"] = stop;

    return request;
}

QJsonObject LLMEngineAPI::buildZhipuAIRequest(const QString& prompt) const
{
    QJsonObject request;
    request["model"] = m_model;
    request["max_tokens"] = m_maxTokens;
    request["temperature"] = m_temperature;

    // 智谱AI使用messages格式（类似OpenAI）
    QJsonArray messages;

    QJsonObject userMessage;
    userMessage["role"] = "user";
    userMessage["content"] = prompt;
    messages.append(userMessage);

    request["messages"] = messages;

    return request;
}

QString LLMEngineAPI::getApiUrl() const
{
    if (m_apiType == APIType::Claude) {
        return "https://api.anthropic.com/v1/messages";
    } else if (m_apiType == APIType::ZhipuAI) {
        return "https://open.bigmodel.cn/api/paas/v4/chat/completions";
    } else {
        return "https://api.openai.com/v1/chat/completions";
    }
}

QNetworkRequest LLMEngineAPI::buildRequest() const
{
    QString url = getApiUrl();
    QNetworkRequest request = QNetworkRequest(QUrl(url));

    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("anthropic-version", "2023-06-01");

    if (m_apiType == APIType::Claude) {
        request.setRawHeader("x-api-key", m_apiKey.toUtf8());
    } else if (m_apiType == APIType::ZhipuAI) {
        // 智谱AI需要JWT token，暂时使用Bearer格式
        // API key格式：id.secret
        QString token = generateZhipuJWT();
        request.setRawHeader("Authorization", "Bearer " + token.toUtf8());
    } else {
        request.setRawHeader("Authorization", "Bearer " + m_apiKey.toUtf8());
    }

    return request;
}

QString LLMEngineAPI::generateZhipuJWT() const
{
    // 智谱AI的API key格式：id.secret
    QStringList parts = m_apiKey.split('.');
    if (parts.size() != 2) {
        qWarning() << "Invalid ZhipuAI API key format";
        return m_apiKey;
    }

    QString id = parts[0];
    QString secret = parts[1];

    // 创建JWT payload
    QJsonObject payload;
    payload["api_key"] = id;
    payload["exp"] = QDateTime::currentSecsSinceEpoch() + 3600;  // 1小时后过期
    payload["timestamp"] = QDateTime::currentSecsSinceEpoch();

    // 创建JWT header
    QJsonObject header;
    header["alg"] = "HS256";
    header["sign_type"] = "SIGN";

    // 简化版：直接返回API key（智谱AI可能支持直接使用）
    // 实际生产环境需要实现完整的JWT签名
    return m_apiKey;
}

} // namespace VG
