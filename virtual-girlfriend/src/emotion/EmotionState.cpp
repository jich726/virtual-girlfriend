#include "EmotionState.h"

namespace VG {

EmotionState::EmotionState(QObject* parent)
    : QObject(parent)
    , m_current(EmotionType::Neutral)
    , m_confidence(0.0f)
    , m_stableFrames(0)
{
}

EmotionState::~EmotionState()
{
}

void EmotionState::updateEmotion(EmotionType newEmotion, float confidence)
{
    if (shouldTransition(newEmotion, confidence)) {
        EmotionType old = m_current;
        m_current = newEmotion;
        m_confidence = confidence;
        emit emotionChanged(old, newEmotion);
    }
}

bool EmotionState::shouldTransition(EmotionType newEmotion, float confidence) const
{
    Q_UNUSED(newEmotion);
    Q_UNUSED(confidence);
    // TODO: 实现状态转换逻辑
    return false;
}

void EmotionState::reset()
{
    m_current = EmotionType::Neutral;
    m_confidence = 0.0f;
    m_stableFrames = 0;
}

} // namespace VG
