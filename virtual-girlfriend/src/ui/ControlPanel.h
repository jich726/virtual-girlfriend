#ifndef CONTROLPANEL_H
#define CONTROLPANEL_H

#include <QWidget>
#include <QPushButton>
#include <QCheckBox>
#include <QSlider>
#include <QLabel>
#include <QGroupBox>
#include <QVBoxLayout>
#include "Types.h"

namespace VG {

/**
 * @brief 控制面板
 * 提供各种设置和控制选项
 */
class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget* parent = nullptr);
    ~ControlPanel();

    // 更新当前情绪显示
    void updateEmotionDisplay(EmotionType emotion);

signals:
    void voiceToggled(bool enabled);
    void cameraToggled(bool enabled);
    void clearHistoryRequested();
    void resetRequested();

private slots:
    void onVoiceToggleChanged(int state);
    void onCameraToggleChanged(int state);
    void onClearHistoryClicked();
    void onResetClicked();

private:
    void setupUI();
    QString emotionToString(EmotionType emotion) const;

private:
    // 语音控制
    QCheckBox* m_voiceCheckBox;
    QCheckBox* m_cameraCheckBox;

    // 当前情绪显示
    QLabel* m_emotionLabel;
    QGroupBox* m_emotionGroup;

    // 按钮
    QPushButton* m_clearHistoryButton;
    QPushButton* m_resetButton;

    // 布局
    QVBoxLayout* m_layout;
};

} // namespace VG

#endif // CONTROLPANEL_H
