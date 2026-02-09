#include "ControlPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>

namespace VG {

ControlPanel::ControlPanel(QWidget* parent)
    : QWidget(parent)
    , m_voiceCheckBox(nullptr)
    , m_cameraCheckBox(nullptr)
    , m_emotionLabel(nullptr)
    , m_emotionGroup(nullptr)
    , m_clearHistoryButton(nullptr)
    , m_resetButton(nullptr)
    , m_layout(nullptr)
{
    setupUI();
}

ControlPanel::~ControlPanel()
{
}

void ControlPanel::setupUI()
{
    m_layout = new QVBoxLayout(this);

    // 情绪显示区域
    m_emotionGroup = new QGroupBox("当前情绪");
    QVBoxLayout* emotionLayout = new QVBoxLayout(m_emotionGroup);

    m_emotionLabel = new QLabel("平静");
    m_emotionLabel->setAlignment(Qt::AlignCenter);
    m_emotionLabel->setStyleSheet(
        "QLabel {"
        "  font-size: 24px;"
        "  font-weight: bold;"
        "  color: #FF69B4;"
        "  padding: 20px;"
        "}"
    );
    emotionLayout->addWidget(m_emotionLabel);

    m_layout->addWidget(m_emotionGroup);

    // 控制选项
    QGroupBox* controlGroup = new QGroupBox("控制选项");
    QVBoxLayout* controlLayout = new QVBoxLayout(controlGroup);

    m_voiceCheckBox = new QCheckBox("启用语音");
    m_voiceCheckBox->setChecked(true);
    m_voiceCheckBox->setStyleSheet("font-size: 14px;");
    controlLayout->addWidget(m_voiceCheckBox);

    m_cameraCheckBox = new QCheckBox("启用摄像头");
    m_cameraCheckBox->setChecked(true);
    m_cameraCheckBox->setStyleSheet("font-size: 14px;");
    controlLayout->addWidget(m_cameraCheckBox);

    m_layout->addWidget(controlGroup);

    // 按钮
    m_clearHistoryButton = new QPushButton("清空对话");
    m_clearHistoryButton->setStyleSheet(
        "QPushButton {"
        "  padding: 10px;"
        "  background-color: #87CEEB;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #4682B4;"
        "}"
    );
    m_layout->addWidget(m_clearHistoryButton);

    m_resetButton = new QPushButton("重置");
    m_resetButton->setStyleSheet(
        "QPushButton {"
        "  padding: 10px;"
        "  background-color: #FF6347;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #CD5C5C;"
        "}"
    );
    m_layout->addWidget(m_resetButton);

    m_layout->addStretch();

    // 连接信号
    connect(m_voiceCheckBox, &QCheckBox::stateChanged,
            this, &ControlPanel::onVoiceToggleChanged);
    connect(m_cameraCheckBox, &QCheckBox::stateChanged,
            this, &ControlPanel::onCameraToggleChanged);
    connect(m_clearHistoryButton, &QPushButton::clicked,
            this, &ControlPanel::onClearHistoryClicked);
    connect(m_resetButton, &QPushButton::clicked,
            this, &ControlPanel::onResetClicked);
}

void ControlPanel::updateEmotionDisplay(EmotionType emotion)
{
    QString emotionText = emotionToString(emotion);
    m_emotionLabel->setText(emotionText);

    // 根据情绪改变颜色
    QString color;
    switch (emotion) {
        case EmotionType::Happy:
            color = "#FFD700";  // 金色
            break;
        case EmotionType::Sad:
            color = "#4682B4";  // 钢蓝色
            break;
        case EmotionType::Angry:
            color = "#FF4500";  // 橙红色
            break;
        case EmotionType::Surprised:
            color = "#FF69B4";  // 亮粉色
            break;
        default:
            color = "#FF69B4";  // 默认粉色
            break;
    }

    m_emotionLabel->setStyleSheet(
        QString(
            "QLabel {"
            "  font-size: 24px;"
            "  font-weight: bold;"
            "  color: %1;"
            "  padding: 20px;"
            "}"
        ).arg(color)
    );
}

QString ControlPanel::emotionToString(EmotionType emotion) const
{
    switch (emotion) {
        case EmotionType::Neutral: return "平静";
        case EmotionType::Happy: return "开心";
        case EmotionType::Sad: return "悲伤";
        case EmotionType::Angry: return "生气";
        case EmotionType::Surprised: return "惊讶";
        case EmotionType::Fear: return "恐惧";
        case EmotionType::Disgust: return "厌恶";
        default: return "未知";
    }
}

void ControlPanel::onVoiceToggleChanged(int state)
{
    emit voiceToggled(state == Qt::Checked);
}

void ControlPanel::onCameraToggleChanged(int state)
{
    emit cameraToggled(state == Qt::Checked);
}

void ControlPanel::onClearHistoryClicked()
{
    emit clearHistoryRequested();
}

void ControlPanel::onResetClicked()
{
    emit resetRequested();
}

} // namespace VG
