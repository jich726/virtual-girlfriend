#include "src/dialogue/LLMEngineAPI.h"
#include <QCoreApplication>
#include <QDebug>
#include <QTimer>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "=== Testing ZhipuAI API ===";

    // 创建API引擎
    VG::LLMEngineAPI apiEngine;

    // 初始化智谱AI
    QString apiKey = "833eba56fd3148b88d87551b24444e16.eDalseizwCBi5jdW";

    qDebug() << "API Key (first 20 chars):" << apiKey.left(20) + "...";
    qDebug() << "API Key length:" << apiKey.length();

    if (!apiEngine.initialize(VG::LLMEngineAPI::APIType::ZhipuAI, apiKey)) {
        qCritical() << "Failed to initialize API engine!";
        return 1;
    }

    qDebug() << "API engine initialized successfully";

    // 设置参数
    apiEngine.setModel("glm-4-flash");
    apiEngine.setTemperature(0.8);
    apiEngine.setMaxTokens(128);

    qDebug() << "Sending test request to ZhipuAI...";

    // 测试提示
    QString prompt = "你是一个温柔体贴的虚拟女友，名叫小Q。你关心哥哥，喜欢和哥哥聊天。请用简短、亲切、活泼的语气回复，不要超过50个字。\n\n哥哥：你好\n\n小Q：";

    // 发送请求
    QString response = apiEngine.generate(prompt);

    qDebug() << "=== Response received ===";
    qDebug() << "Response:" << response;
    qDebug() << "Length:" << response.length();

    // 退出程序
    QTimer::singleShot(1000, &app, &QCoreApplication::quit);

    return app.exec();
}
