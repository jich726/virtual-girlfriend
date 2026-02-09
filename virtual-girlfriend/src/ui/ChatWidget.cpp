#include "ChatWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QDateTime>

namespace VG {

ChatWidget::ChatWidget(QWidget* parent)
    : QWidget(parent)
    , m_chatHistory(nullptr)
    , m_inputEdit(nullptr)
    , m_sendButton(nullptr)
    , m_layout(nullptr)
    , m_isTyping(false)
{
    setupUI();
}

ChatWidget::~ChatWidget()
{
}

void ChatWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);

    // 聊天历史显示区域
    m_chatHistory = new QTextEdit();
    m_chatHistory->setReadOnly(true);
    m_chatHistory->setStyleSheet(
        "QTextEdit {"
        "  background-color: #ffffff;"
        "  border: 1px solid #e0e0e0;"
        "  border-radius: 8px;"
        "  padding: 10px;"
        "  font-size: 14px;"
        "}"
    );
    m_layout->addWidget(m_chatHistory, 1);

    // 输入区域
    QWidget* inputWidget = new QWidget();
    QHBoxLayout* inputLayout = new QHBoxLayout(inputWidget);

    m_inputEdit = new QLineEdit();
    m_inputEdit->setPlaceholderText("输入消息...");
    m_inputEdit->setStyleSheet(
        "QLineEdit {"
        "  padding: 10px;"
        "  border: 1px solid #e0e0e0;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "}"
    );
    inputLayout->addWidget(m_inputEdit, 1);

    m_sendButton = new QPushButton("发送");
    m_sendButton->setStyleSheet(
        "QPushButton {"
        "  padding: 10px 20px;"
        "  background-color: #FF69B4;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background-color: #FF1493;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #DB7093;"
        "}"
    );
    inputLayout->addWidget(m_sendButton);

    m_layout->addWidget(inputWidget);

    // 连接信号
    connect(m_sendButton, &QPushButton::clicked,
            this, &ChatWidget::onSendButtonClicked);
    connect(m_inputEdit, &QLineEdit::returnPressed,
            this, &ChatWidget::onReturnPressed);
}

void ChatWidget::addMessage(const QString& sender, const QString& message, bool isUser)
{
    QString html;

    if (isUser) {
        html = QString(
            "<div style='text-align: right; margin: 10px 0;'>"
            "<div style='display: inline-block; background-color: #FF69B4; "
            "color: white; padding: 8px 12px; border-radius: 8px; "
            "max-width: 70%;'>"
            "%1"
            "</div></div>"
        ).arg(message.toHtmlEscaped());
    } else {
        html = QString(
            "<div style='text-align: left; margin: 10px 0;'>"
            "<div style='display: inline-block; background-color: #f0f0f0; "
            "color: #333; padding: 8px 12px; border-radius: 8px; "
            "max-width: 70%;'>"
            "<b>%1</b><br/>%2"
            "</div></div>"
        ).arg(sender).arg(message.toHtmlEscaped());
    }

    appendMessage(html);
}

void ChatWidget::showTypingIndicator()
{
    m_isTyping = true;
    QString html =
        "<div style='text-align: left; margin: 10px 0; color: #999;'>"
        "小Q正在输入..."
        "</div>";
    appendMessage(html);
}

void ChatWidget::hideTypingIndicator()
{
    m_isTyping = false;
}

void ChatWidget::clearHistory()
{
    m_chatHistory->clear();
}

void ChatWidget::onSendButtonClicked()
{
    QString text = m_inputEdit->text().trimmed();
    if (!text.isEmpty()) {
        emit messageSent(text);
        m_inputEdit->clear();

        // 显示用户消息
        addMessage("我", text, true);
    }
}

void ChatWidget::onReturnPressed()
{
    onSendButtonClicked();
}

void ChatWidget::appendMessage(const QString& html)
{
    // 滚动到底部
    m_chatHistory->moveCursor(QTextCursor::End);
    m_chatHistory->insertHtml(html);
    m_chatHistory->moveCursor(QTextCursor::End);
}

} // namespace VG
