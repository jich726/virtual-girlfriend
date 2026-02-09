#ifndef TYPES_H
#define TYPES_H

#include <QString>
#include <QVector>
#include <QMap>
#include <QVariant>

namespace VG {

// 情绪类型枚举
enum class EmotionType {
    Neutral,
    Happy,
    Sad,
    Angry,
    Surprised,
    Fear,
    Disgust
};

// 情绪识别结果
struct EmotionResult {
    EmotionType emotion;
    float confidence;
    QVector<float> actionUnits;  // 面部动作单元

    EmotionResult() : emotion(EmotionType::Neutral), confidence(0.0f) {}
    EmotionResult(EmotionType e, float c) : emotion(e), confidence(c) {}
};

// 对话上下文
struct ChatContext {
    QString currentEmotion;
    QVector<QPair<QString, QString>> history;  // {user, assistant}
    QString userName;
    QString girlName = "小Q";

    void addToHistory(const QString& userMsg, const QString& assistantMsg) {
        history.append({userMsg, assistantMsg});
        // 保持最多20条历史
        while (history.size() > 20) {
            history.removeFirst();
        }
    }

    QString formatHistory() const {
        QString result;
        for (const auto& pair : history) {
            result += "主人：" + pair.first + "\n";
            result += girlName + "：" + pair.second + "\n";
        }
        return result;
    }
};

// TTS参数
struct TTSParams {
    float pitch;   // 音高
    float speed;   // 语速
    float energy;  // 能量

    TTSParams(float p = 1.0f, float s = 1.0f, float e = 1.0f)
        : pitch(p), speed(s), energy(e) {}
};

// 事件类型
enum class EventType {
    EmotionChanged,
    UserMessage,
    AssistantResponse,
    VoiceInput,
    VoiceOutput
};

// 事件数据
struct Event {
    EventType type;
    QVariant data;

    Event(EventType t, const QVariant& d = QVariant()) : type(t), data(d) {}
};

} // namespace VG

#endif // TYPES_H
