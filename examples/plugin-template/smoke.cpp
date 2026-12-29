#include "devicehub/IDevice.h"
#include "devicehub/IPlugin.h"
#include "devicehub/Version.h"

#include <QCoreApplication>
#include <QPluginLoader>
#include <QDebug>

#include <memory>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    if (app.arguments().size() != 2) {
        qCritical() << "Usage: devicehub_template_smoke <plugin-path>";
        return 2;
    }

    QPluginLoader loader(app.arguments().at(1));
    QObject *pluginObject = loader.instance();
    if (!pluginObject) {
        qCritical() << "Could not load plugin:" << loader.errorString();
        return 1;
    }

    auto *plugin = qobject_cast<devicehub::IPlugin *>(pluginObject);
    if (!plugin || plugin->apiVersion() != devicehub::kApiVersion) {
        qCritical() << "Plugin interface or API version is incompatible";
        return 1;
    }

    std::unique_ptr<devicehub::IDevice> device(plugin->createDevice({}, nullptr));
    if (!device || device->state() != devicehub::ConnectionState::Disconnected) {
        qCritical() << "Plugin did not create a valid disconnected device";
        return 1;
    }

    device->connectDevice();
    if (device->state() != devicehub::ConnectionState::Connected) {
        qCritical() << "Device connection call did not update its state";
        return 1;
    }

    device.reset();
    return 0;
}
