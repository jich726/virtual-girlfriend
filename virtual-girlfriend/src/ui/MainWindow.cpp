#include "MainWindow.h"
#include "ChatWidget.h"
#include "ControlPanel.h"
#include "../live2d/Live2DRenderer.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QMessageBox>

namespace VG {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_live2DRenderer(nullptr)
    , m_chatWidget(nullptr)
    , m_controlPanel(nullptr)
    , m_splitter(nullptr)
{
    setWindowTitle("Virtual Girlfriend - 小Q");
    resize(1280, 720);

    setupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 创建中央部件
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

    // 创建分割器
    m_splitter = new QSplitter(Qt::Horizontal, this);

    // 左侧：Live2D渲染区域（先用一个占位widget）
    QWidget* live2dPlaceholder = new QWidget();
    live2dPlaceholder->setMinimumSize(640, 720);
    live2dPlaceholder->setStyleSheet("background-color: #f0f0f0;");
    m_splitter->addWidget(live2dPlaceholder);

    // 右侧：聊天和控制面板
    QWidget* rightPanel = new QWidget();
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);

    // 聊天窗口
    m_chatWidget = new ChatWidget(rightPanel);
    rightLayout->addWidget(m_chatWidget, 1);

    // 控制面板
    m_controlPanel = new ControlPanel(rightPanel);
    rightLayout->addWidget(m_controlPanel);

    m_splitter->addWidget(rightPanel);

    // 设置分割器比例
    m_splitter->setStretchFactor(0, 2);
    m_splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(m_splitter);

    // 连接信号槽
    connectSignals();
}

void MainWindow::connectSignals()
{
    if (m_chatWidget && m_controlPanel) {
        connect(m_chatWidget, &ChatWidget::messageSent,
                this, &MainWindow::userMessage);
    }

    if (m_controlPanel) {
        connect(m_controlPanel, &ControlPanel::clearHistoryRequested,
                m_chatWidget, &ChatWidget::clearHistory);
    }
}

void MainWindow::setLive2DRenderer(Live2DRenderer* renderer)
{
    if (m_live2DRenderer) {
        // 移除旧的renderer
        delete m_live2DRenderer;
    }

    m_live2DRenderer = renderer;

    if (m_live2DRenderer) {
        // 替换占位widget
        // 注意：实际实现时需要更复杂的逻辑
        m_live2DRenderer->setParent(m_splitter);
    }
}

void MainWindow::setChatWidget(ChatWidget* chat)
{
    m_chatWidget = chat;
}

void MainWindow::setControlPanel(ControlPanel* panel)
{
    m_controlPanel = panel;
}

void MainWindow::addAssistantMessage(const QString& message)
{
    if (m_chatWidget) {
        m_chatWidget->addMessage("小Q", message, false);
    }
}

} // namespace VG
