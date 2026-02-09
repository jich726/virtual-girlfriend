#include "EventBus.h"
#include <QMutexLocker>

namespace VG {

EventBus::EventBus(QObject* parent)
    : QObject(parent)
{
}

EventBus::~EventBus()
{
    QMutexLocker locker(&m_mutex);
    m_subscriptions.clear();
}

void EventBus::subscribe(EventType type, EventCallback callback)
{
    QMutexLocker locker(&m_mutex);

    Subscription sub;
    sub.type = type;
    sub.callback = callback;

    m_subscriptions.append(sub);
}

void EventBus::publish(const Event& event)
{
    // 复制订阅列表以避免死锁
    QVector<Subscription> subscriptions;
    {
        QMutexLocker locker(&m_mutex);
        subscriptions = m_subscriptions;
    }

    // 调用所有相关订阅者
    for (const auto& sub : subscriptions) {
        if (sub.type == event.type) {
            sub.callback(event);
        }
    }

    // 同时发射Qt信号（用于UI连接）
    // 暂时禁用 - Event结构体缺少value()和toString()方法
    /*
    switch (event.type) {
        case EventType::EmotionChanged:
            emit emotionChanged(event.value<EmotionType>());
            break;
        case EventType::UserMessage:
            emit userMessage(event.toString());
            break;
        case EventType::AssistantResponse:
            emit assistantResponse(event.toString());
            break;
        default:
            break;
    }
    */
}

void EventBus::unsubscribe(EventType type)
{
    QMutexLocker locker(&m_mutex);

    for (int i = m_subscriptions.size() - 1; i >= 0; --i) {
        if (m_subscriptions[i].type == type) {
            m_subscriptions.removeAt(i);
        }
    }
}

} // namespace VG
