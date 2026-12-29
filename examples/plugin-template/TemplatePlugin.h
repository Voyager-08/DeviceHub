#pragma once

#include "devicehub/IPlugin.h"

#include <QObject>

class DeviceHubTemplatePlugin final : public QObject, public devicehub::IPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.devicehub.IPlugin/1.0" FILE "metadata.json")
    Q_INTERFACES(devicehub::IPlugin)

public:
    QString pluginId() const override;
    QString displayName() const override;
    QString version() const override;
    int apiVersion() const override;
    QStringList capabilityIds() const override;
    QList<devicehub::ParamSpec> paramSpecs() const override;
    devicehub::IDevice *createDevice(const QVariantMap &params,
                                     QObject *parent) override;
};
