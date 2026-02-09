#ifndef MOTIONMANAGER_H
#define MOTIONMANAGER_H

#include <QObject>
#include <QString>
#include <QMap>
#include "Types.h"

namespace VG {

/**
 * @brief 动作管理器
 * 管理Live2D模型的动作文件和播放
 */
class MotionManager : public QObject {
    Q_OBJECT

public:
    explicit MotionManager(QObject* parent = nullptr);
    ~MotionManager();

    // 加载所有动作
    bool loadMotions(const QString& modelPath);

    // 播放情绪对应的动作
    void playEmotionMotion(EmotionType emotion);

    // 播放指定动作
    void playMotion(const QString& motionName);

    // 停止当前动作
    void stopMotion();

    // 设置自动动作（呼吸、眨眼等）
    void setAutoMotionEnabled(const QString& motionName, bool enabled);

private:
    // 动作名称到文件路径的映射
    QMap<QString, QString> m_motionFiles;

    // 情绪到动作的映射
    QMap<EmotionType, QString> m_emotionToMotion;

    // 当前播放的动作
    QString m_currentMotion;
};

} // namespace VG

#endif // MOTIONMANAGER_H
