#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QString>

namespace VG {

/**
 * @brief 聊天窗口组件
 * 显示对话历史和输入框
 */
class ChatWidget : public QWidget {
    Q_OBJECT

public:
    explicit ChatWidget(QWidget* parent = nullptr);
    ~ChatWidget();

    // 添加消息到聊天历史
    void addMessage(const QString& sender, const QString& message, bool isUser = false);

    // 显示助手正在输入
    void showTypingIndicator();
    void hideTypingIndicator();

    // 清空聊天历史
    void clearHistory();

signals:
    void messageSent(const QString& message);

private slots:
    void onSendButtonClicked();
    void onReturnPressed();

private:
    void setupUI();
    void appendMessage(const QString& html);

private:
    QTextEdit* m_chatHistory;
    QLineEdit* m_inputEdit;
    QPushButton* m_sendButton;
    QVBoxLayout* m_layout;

    bool m_isTyping;
};

} // namespace VG

#endif // CHATWIDGET_H
