#pragma once

#include "devicehub/Export.h"

#include <QObject>
#include <QString>

namespace devicehub {

// 能力基类:UI 只关心设备是否具备某能力,不关心设备类型
class DEVICEHUB_CORE_EXPORT ICapability : public QObject
{
    Q_OBJECT

public:
    explicit ICapability(QObject *parent = nullptr);
    ~ICapability() override;

    virtual QString capabilityId() const = 0;
};

} // namespace devicehub
