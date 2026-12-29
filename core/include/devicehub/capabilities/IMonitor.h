#pragma once

#include "devicehub/ICapability.h"
#include "devicehub/Export.h"

#include <QVariantMap>

namespace devicehub {

// 周期采样/监视能力(CPU、温度、传感器等)
class DEVICEHUB_CORE_EXPORT IMonitor : public ICapability
{
    Q_OBJECT

public:
    explicit IMonitor(QObject *parent = nullptr);
    ~IMonitor() override;

    QString capabilityId() const override { return QStringLiteral("monitor"); }

    virtual void startMonitoring(int intervalMs) = 0;
    virtual void stopMonitoring() = 0;

signals:
    void sampleReceived(const QVariantMap &sample);
};

} // namespace devicehub
