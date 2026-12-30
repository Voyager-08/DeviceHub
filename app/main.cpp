#include "ui/shell/MainWindow.h"

#include "devicehub/Types.h"
#include "manager/DeviceManager.h"
#include "manager/PluginManager.h"
#include "manager/SessionManager.h"

#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QIcon>
#include <QTextStream>

#include <spdlog/spdlog.h>
#ifdef Q_OS_WIN
#include <spdlog/sinks/msvc_sink.h>
#endif

namespace {
spdlog::level::level_enum logLevel(QtMsgType type)
{
    switch (type) {
    case QtDebugMsg:    return spdlog::level::debug;
    case QtInfoMsg:     return spdlog::level::info;
    case QtWarningMsg:  return spdlog::level::warn;
    case QtCriticalMsg: return spdlog::level::err;
    case QtFatalMsg:    return spdlog::level::critical;
    }
    return spdlog::level::info;
}

void logQtMessage(QtMsgType type, const QMessageLogContext &context, const QString &message)
{
    const spdlog::source_loc source{context.file, context.line, context.function};
    spdlog::log(source, logLevel(type), "{}", qFormatLogMessage(type, context, message).toStdString());
}
} // namespace

int main(int argc, char *argv[])
{
#ifdef Q_OS_WIN
    spdlog::default_logger()->sinks().push_back(std::make_shared<spdlog::sinks::msvc_sink_mt>());
#endif
    spdlog::set_level(spdlog::level::debug);
    spdlog::flush_on(spdlog::level::warn);
    qInstallMessageHandler(logQtMessage);

    QApplication app(argc, argv);
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/DeviceHub.png")));

    QFile qssFile(QStringLiteral(":/app.qss"));
    if (qssFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&qssFile);
        app.setStyleSheet(stream.readAll());
        qssFile.close();
    }

    QCoreApplication::setOrganizationName(QStringLiteral("DeviceHub"));
    QCoreApplication::setApplicationName(QStringLiteral("DeviceHub"));
    QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));

    devicehub::registerMetaTypes();

    // 插件目录固定为 <应用目录>/plugins
    const QString pluginDir =
        QDir(QCoreApplication::applicationDirPath())
            .filePath(QStringLiteral("plugins"));

    devicehub::PluginManager pluginManager;
    pluginManager.setPluginDirectory(pluginDir);

    devicehub::DeviceManager deviceManager(&pluginManager);

    QString configError;
    if (!deviceManager.load(&configError))
        qWarning().noquote() << "Failed to load device config:" << configError;

    pluginManager.setPluginEnabledStates(
        deviceManager.configStore().loadPluginEnabledStates());

    pluginManager.loadAll();

    devicehub::SessionManager sessionManager(&deviceManager);

    devicehub::MainWindow window(&pluginManager, &deviceManager,
                                 &sessionManager);
    window.show();

    return QApplication::exec();
}
