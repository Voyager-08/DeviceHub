#include "TemplatePlugin.h"

#include "devicehub/IDevice.h"
#include "devicehub/Version.h"

namespace {

class TemplateDevice final : public devicehub::IDevice
{
public:
    explicit TemplateDevice(QObject *parent)
        : IDevice(parent)
    {
    }

    QString deviceId() const override { return QStringLiteral("template-device"); }
    QString displayName() const override { return QStringLiteral("Template Device"); }
    QString pluginId() const override { return QStringLiteral("template"); }
    devicehub::ConnectionState state() const override { return m_state; }

    void connectDevice() override
    {
        m_state = devicehub::ConnectionState::Connected;
        emit stateChanged(m_state);
    }

    void disconnectDevice() override
    {
        m_state = devicehub::ConnectionState::Disconnected;
        emit stateChanged(m_state);
    }

    QStringList capabilityIds() const override { return {}; }
    devicehub::ICapability *capability(const QString &) override { return nullptr; }
    QList<devicehub::DashboardItemSpec> dashboardItems() const override { return {}; }
    QVariant dashboardValue(const QString &) const override { return {}; }

private:
    devicehub::ConnectionState m_state = devicehub::ConnectionState::Disconnected;
};

} // namespace

QString DeviceHubTemplatePlugin::pluginId() const
{
    return QStringLiteral("template");
}

QString DeviceHubTemplatePlugin::displayName() const
{
    return QStringLiteral("DeviceHub Plugin Template");
}

QString DeviceHubTemplatePlugin::version() const
{
    return QStringLiteral("1.0.0");
}

int DeviceHubTemplatePlugin::apiVersion() const
{
    return devicehub::kApiVersion;
}

QStringList DeviceHubTemplatePlugin::capabilityIds() const
{
    return {};
}

QList<devicehub::ParamSpec> DeviceHubTemplatePlugin::paramSpecs() const
{
    return {};
}

devicehub::IDevice *DeviceHubTemplatePlugin::createDevice(const QVariantMap &,
                                                          QObject *parent)
{
    return new TemplateDevice(parent);
}
