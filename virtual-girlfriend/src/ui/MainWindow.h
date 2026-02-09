#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include "Types.h"

namespace VG {

// 前置声明
class Live2DRenderer;
class ChatWidget;
class ControlPanel;

/**
 * @brief 主窗口
 * 应用程序的主界面
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    // 设置各个组件
    void setLive2DRenderer(Live2DRenderer* renderer);
    void setChatWidget(ChatWidget* chat);
    void setControlPanel(ControlPanel* panel);

    // 添加助手回复到聊天窗口
    void addAssistantMessage(const QString& message);

signals:
    void userMessage(const QString& message);
    void emotionChanged(EmotionType emotion);

private:
    void setupUI();
    void connectSignals();

private:
    Live2DRenderer* m_live2DRenderer;
    ChatWidget* m_chatWidget;
    ControlPanel* m_controlPanel;

    // 布局
    QSplitter* m_splitter;
};

} // namespace VG

#endif // MAINWINDOW_H
