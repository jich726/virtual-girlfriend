#ifndef TTSENGINE_H
#define TTSENGINE_H

#include <QObject>
#include <QString>
// #include <QAudioSink>  // Qt Multimedia disabled - voice not implemented
#include <QByteArray>
#include <QMutex>
#include "Types.h"

// VITS 前置声明（实际集成时需要替换）
namespace VITS {
    class Model;
}

namespace VG {

/**
 * @brief 语音合成引擎 (TTS)
 * 使用VITS进行文字转语音
 */
class TTSEngine : public QObject {
    Q_OBJECT

public:
    explicit TTSEngine(QObject* parent = nullptr);
    ~TTSEngine();

    // 初始化TTS模型
    bool initialize(const QString& modelPath);

    // 合成并播放语音
    void speak(const QString& text, EmotionType emotion = EmotionType::Neutral);

    // 仅合成语音（不播放）
    QByteArray synthesize(const QString& text, EmotionType emotion = EmotionType::Neutral);

    // 停止播放
    void stop();

    // 是否正在播放
    bool isSpeaking() const { return m_speaking; }

signals:
    void playbackStarted();
    void playbackFinished();
    void error(const QString& message);

private slots:
    void onPlaybackFinished();

private:
    // 加载VITS模型
    bool loadModel(const QString& modelPath);

    // 获取情绪对应的TTS参数
    TTSParams getEmotionParams(EmotionType emotion) const;

    // 播放音频数据
    void playAudio(const QByteArray& audioData);

private:
    VITS::Model* m_model;
    QAudioSink* m_audioOutput;
    QIODevice* m_audioDevice;

    QMutex m_mutex;
    bool m_speaking;
    bool m_initialized;

    QString m_modelPath;
};

} // namespace VG

#endif // TTSENGINE_H
