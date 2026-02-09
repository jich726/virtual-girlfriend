#include <QCoreApplication>
#include <QDebug>
#include "Application.h"
#include "MainWindow.h"
#include "Defines.h"

int main(int argc, char* argv[])
{
    // 设置应用程序信息
    QCoreApplication::setApplicationName(APP_NAME);
    QCoreApplication::setApplicationVersion(APP_VERSION);
    QCoreApplication::setOrganizationName("Virtual Girlfriend");

    // 创建应用程序实例
    VG::Application app(argc, argv);

    // 打印启动信息
    qInfo() << "========================================";
    qInfo() << APP_NAME << "v" << APP_VERSION;
    qInfo() << "========================================";
    qInfo() << "Initializing...";

    // 初始化所有模块
    if (!app.initialize()) {
        qCritical() << "Failed to initialize application!";
        return 1;
    }

    qInfo() << "Initialization complete!";
    qInfo() << "Starting main loop...";

    // 显示主窗口
    if (app.mainWindow()) {
        app.mainWindow()->show();
    }

    // 运行事件循环
    return app.exec();
}
