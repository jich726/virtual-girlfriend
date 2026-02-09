#ifndef EVENTBUS_H
#define EVENTBUS_H

#include <QObject>
#include <QVector>
#include <QMutex>
#include <functional>
#include "Types.h"

namespace VG {

/**
 * @brief 事件总线
 * 用于模块间解耦通信
 */
class EventBus : public QObject {
    Q_OBJECT

public:
    using EventCallback = std::function<void(const Event&)>;

    explicit EventBus(QObject* parent = nullptr);
    ~EventBus();

    // 订阅事件
    void subscribe(EventType type, EventCallback callback);

    // 发布事件
    void publish(const Event& event);

    // 取消订阅
    void unsubscribe(EventType type);

signals:
    // Qt信号版本（可选使用）
    void emotionChanged(EmotionType emotion);
    void userMessage(const QString& message);
    void assistantResponse(const QString& response);

private:
    struct Subscription {
        EventType type;
        EventCallback callback;
    };

    QMutex m_mutex;
    QVector<Subscription> m_subscriptions;
};

} // namespace VG

#endif // EVENTBUS_H
