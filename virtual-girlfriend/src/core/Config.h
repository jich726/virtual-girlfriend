#ifndef CONFIG_H
#define CONFIG_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QJsonDocument>
#include "Types.h"
#include "Defines.h"

namespace VG {

/**
 * @brief 配置管理类
 * 负责加载、保存和访问配置
 */
class Config : public QObject {
    Q_OBJECT

public:
    explicit Config(QObject* parent = nullptr);
    ~Config();

    // 加载配置文件
    bool load(const QString& filePath = "config.json");

    // 保存配置文件
    bool save(const QString& filePath = "config.json");

    // Live2D配置
    struct Live2DConfig {
        QString modelPath = LIVE2D_MODEL_PATH;
        bool autoBlink = true;
        bool autoBreathe = true;
        bool eyeFollowing = true;
    } live2d;

    // 表情识别配置
    struct EmotionConfig {
        bool enabled = true;
        int cameraId = 0;
        int detectionFps = EMOTION_DETECTION_FPS;
        int smoothingWindow = EMOTION_SMOOTHING_WINDOW;
    } emotion;

    // LLM配置
    struct LLMConfig {
        QString modelPath = MODELS_PATH "deepseek-r1-distill-qwen-7b.Q4_K_M.gguf";
        int contextLength = DEFAULT_CONTEXT_LENGTH;
        float temperature = DEFAULT_TEMPERATURE;
        float topP = DEFAULT_TOP_P;
        int nThreads = 4;
        bool useAPI = false;  // 是否使用API而非本地模型
        QString apiType = "claude";  // "claude" 或 "openai"
        QString apiKey = "";  // API密钥
        QString apiModel = "claude-3-5-sonnet-20241022";  // API模型名称
        int maxTokens = 256;  // API最大token数
    } llm;

    // 语音配置
    struct VoiceConfig {
        bool asrEnabled = true;
        bool ttsEnabled = true;
        QString whisperModel = MODELS_PATH "whisper-base.bin";
        QString vitsModel = MODELS_PATH "vits_model.pth";
        int sampleRate = AUDIO_SAMPLE_RATE;
    } voice;

    // UI配置
    struct UIConfig {
        QString theme = "light";
        int chatHistorySize = MAX_HISTORY_SIZE;
    } ui;

    // 从JSON加载
    void fromJson(const QJsonObject& json);

    // 转换为JSON
    QJsonObject toJson() const;

private:
    QString m_filePath;
};

} // namespace VG

#endif // CONFIG_H
