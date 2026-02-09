#ifndef ASRENGINE_H
#define ASRENGINE_H

#include <QObject>
// #include <QAudioSource>  // Qt Multimedia disabled - voice not implemented
#include <QIODevice>
#include <QByteArray>
#include <QMutex>

// Whisper 前置声明（实际集成时需要替换）
struct whisper_context;

namespace VG {

/**
 * @brief 语音识别引擎 (ASR)
 * 使用Whisper进行语音转文字
 */
class ASREngine : public QObject {
    Q_OBJECT

public:
    explicit ASREngine(QObject* parent = nullptr);
    ~ASREngine();

    // 初始化Whisper模型
    bool initialize(const QString& modelPath);

    // 开始监听
    bool startListening();

    // 停止监听
    void stopListening();

    // 是否正在监听
    bool isListening() const { return m_listening; }

signals:
    void textRecognized(const QString& text);
    void error(const QString& message);

private slots:
    void onAudioDataReceived();

private:
    // 加载Whisper模型
    bool loadModel(const QString& modelPath);

    // 处理音频数据
    QString processAudio(const QByteArray& audioData);

    // 语音活动检测 (VAD)
    bool detectVoiceActivity(const QByteArray& audio);

private:
    whisper_context* m_ctx;
    QAudioSource* m_audioInput;
    QIODevice* m_audioDevice;
    QByteArray m_audioBuffer;

    QMutex m_mutex;
    bool m_listening;
    bool m_initialized;

    // VAD相关
    float m_energyThreshold;
    int m_silenceFrames;
    const int MAX_SILENCE_FRAMES = 30;
};

} // namespace VG

#endif // ASRENGINE_H
