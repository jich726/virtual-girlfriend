#include "Config.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

namespace VG {

Config::Config(QObject* parent)
    : QObject(parent)
{
}

Config::~Config()
{
}

bool Config::load(const QString& filePath)
{
    m_filePath = filePath;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Failed to open config file:" << filePath;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);

    if (error.error != QJsonParseError::NoError) {
        qWarning() << "Failed to parse config JSON:" << error.errorString();
        return false;
    }

    fromJson(doc.object());
    qDebug() << "Config loaded from:" << filePath;
    return true;
}

bool Config::save(const QString& filePath)
{
    QString path = filePath.isEmpty() ? m_filePath : filePath;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed to open config file for writing:" << path;
        return false;
    }

    QJsonDocument doc(toJson());
    file.write(doc.toJson());
    file.close();

    qDebug() << "Config saved to:" << path;
    return true;
}

void Config::fromJson(const QJsonObject& json)
{
    // Live2D配置
    QJsonObject live2dObj = json["live2d"].toObject();
    live2d.modelPath = live2dObj["model_path"].toString(live2d.modelPath);
    live2d.autoBlink = live2dObj["auto_blink"].toBool(live2d.autoBlink);
    live2d.autoBreathe = live2dObj["auto_breathe"].toBool(live2d.autoBreathe);
    live2d.eyeFollowing = live2dObj["eye_following"].toBool(live2d.eyeFollowing);

    // 表情识别配置
    QJsonObject emotionObj = json["emotion"].toObject();
    emotion.enabled = emotionObj["enabled"].toBool(emotion.enabled);
    emotion.cameraId = emotionObj["camera_id"].toInt(emotion.cameraId);
    emotion.detectionFps = emotionObj["detection_fps"].toInt(emotion.detectionFps);
    emotion.smoothingWindow = emotionObj["smoothing_window"].toInt(emotion.smoothingWindow);

    // LLM配置
    QJsonObject llmObj = json["llm"].toObject();
    llm.modelPath = llmObj["model_path"].toString(llm.modelPath);
    llm.contextLength = llmObj["context_length"].toInt(llm.contextLength);
    llm.temperature = static_cast<float>(llmObj["temperature"].toDouble(llm.temperature));
    llm.topP = static_cast<float>(llmObj["top_p"].toDouble(llm.topP));
    llm.nThreads = llmObj["n_threads"].toInt(llm.nThreads);
    llm.useAPI = llmObj["use_api"].toBool(llm.useAPI);
    llm.apiType = llmObj["api_type"].toString(llm.apiType);
    llm.apiKey = llmObj["api_key"].toString(llm.apiKey);
    llm.apiModel = llmObj["api_model"].toString(llm.apiModel);
    llm.maxTokens = llmObj["max_tokens"].toInt(llm.maxTokens);
    // llm.nBatch = llmObj["n_batch"].toInt(llm.nBatch);
    // llm.useMmap = llmObj["use_mmap"].toBool(llm.useMmap);
    // llm.f16Kv = llmObj["f16_kv"].toBool(llm.f16Kv);
    // llm.numa = llmObj["numa"].toInt(llm.numa);

    // 语音配置
    QJsonObject voiceObj = json["voice"].toObject();
    voice.asrEnabled = voiceObj["asr_enabled"].toBool(voice.asrEnabled);
    voice.ttsEnabled = voiceObj["tts_enabled"].toBool(voice.ttsEnabled);
    // voice.ttsEngine = voiceObj["tts_engine"].toString("edge-tts");
    voice.whisperModel = voiceObj["whisper_model"].toString(voice.whisperModel);
    voice.vitsModel = voiceObj["vits_model"].toString(voice.vitsModel);
    voice.sampleRate = voiceObj["sample_rate"].toInt(voice.sampleRate);
    // voice.edgeVoice = voiceObj["edge_voice"].toString(voice.edgeVoice);

    // UI配置
    QJsonObject uiObj = json["ui"].toObject();
    ui.theme = uiObj["theme"].toString(ui.theme);
    ui.chatHistorySize = uiObj["chat_history_size"].toInt(ui.chatHistorySize);
}

QJsonObject Config::toJson() const
{
    QJsonObject json;

    // Live2D配置
    QJsonObject live2dObj;
    live2dObj["model_path"] = live2d.modelPath;
    live2dObj["auto_blink"] = live2d.autoBlink;
    live2dObj["auto_breathe"] = live2d.autoBreathe;
    live2dObj["eye_following"] = live2d.eyeFollowing;
    json["live2d"] = live2dObj;

    // 表情识别配置
    QJsonObject emotionObj;
    emotionObj["enabled"] = emotion.enabled;
    emotionObj["camera_id"] = emotion.cameraId;
    emotionObj["detection_fps"] = emotion.detectionFps;
    emotionObj["smoothing_window"] = emotion.smoothingWindow;
    json["emotion"] = emotionObj;

    // LLM配置
    QJsonObject llmObj;
    llmObj["model_path"] = llm.modelPath;
    llmObj["context_length"] = llm.contextLength;
    llmObj["temperature"] = llm.temperature;
    llmObj["top_p"] = llm.topP;
    llmObj["n_threads"] = llm.nThreads;
    llmObj["use_api"] = llm.useAPI;
    llmObj["api_type"] = llm.apiType;
    llmObj["api_key"] = llm.apiKey;
    llmObj["api_model"] = llm.apiModel;
    llmObj["max_tokens"] = llm.maxTokens;
    // llmObj["n_batch"] = llm.nBatch;
    // llmObj["use_mmap"] = llm.useMmap;
    // llmObj["f16_kv"] = llm.f16Kv;
    // llmObj["numa"] = llm.numa;
    json["llm"] = llmObj;

    // 语音配置
    QJsonObject voiceObj;
    voiceObj["asr_enabled"] = voice.asrEnabled;
    voiceObj["tts_enabled"] = voice.ttsEnabled;
    // voiceObj["tts_engine"] = voice.ttsEngine;
    voiceObj["whisper_model"] = voice.whisperModel;
    voiceObj["vits_model"] = voice.vitsModel;
    voiceObj["sample_rate"] = voice.sampleRate;
    // voiceObj["edge_voice"] = voice.edgeVoice;
    json["voice"] = voiceObj;

    // UI配置
    QJsonObject uiObj;
    uiObj["theme"] = ui.theme;
    uiObj["chat_history_size"] = ui.chatHistorySize;
    json["ui"] = uiObj;

    return json;
}

} // namespace VG
