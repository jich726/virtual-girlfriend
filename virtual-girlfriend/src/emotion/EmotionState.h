#ifndef EMOTIONSTATE_H
#define EMOTIONSTATE_H

#include <QObject>
#include "Types.h"

namespace VG {

/**
 * @brief 情绪状态机
 * 管理情绪状态的切换和平滑
 */
class EmotionState : public QObject {
    Q_OBJECT

public:
    explicit EmotionState(QObject* parent = nullptr);
    ~EmotionState();

    // 更新情绪状态
    void updateEmotion(EmotionType newEmotion, float confidence);

    // 获取当前情绪
    EmotionType getCurrentEmotion() const { return m_current; }

    // 检查是否应该切换到新情绪
    bool shouldTransition(EmotionType newEmotion, float confidence) const;

    // 重置状态
    void reset();

signals:
    void emotionChanged(EmotionType oldEmotion, EmotionType newEmotion);

private:
    EmotionType m_current;
    float m_confidence;
    int m_stableFrames;

    // 最小稳定帧数
    const int MIN_STABLE_FRAMES = ::MIN_STABLE_FRAMES;
};

} // namespace VG

#endif // EMOTIONSTATE_H
