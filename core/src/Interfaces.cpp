#include "devicehub/ICapability.h"
#include "devicehub/IDevice.h"
#include "devicehub/ITransport.h"
#include "devicehub/capabilities/ICommand.h"
#include "devicehub/capabilities/IFileTransfer.h"
#include "devicehub/capabilities/IMonitor.h"
#include "devicehub/capabilities/IMotion.h"
#include "devicehub/capabilities/IRegister.h"
#include "devicehub/capabilities/ITerminal.h"

namespace devicehub {

ICapability::ICapability(QObject *parent)
    : QObject(parent)
{
}

ICapability::~ICapability() = default;

IDevice::IDevice(QObject *parent)
    : QObject(parent)
{
}

IDevice::~IDevice() = default;

ITransport::ITransport(QObject *parent)
    : QObject(parent)
{
}

ITransport::~ITransport() = default;

ICommand::ICommand(QObject *parent)
    : ICapability(parent)
{
}

ICommand::~ICommand() = default;

IFileTransfer::IFileTransfer(QObject *parent)
    : ICapability(parent)
{
}

IFileTransfer::~IFileTransfer() = default;

IMonitor::IMonitor(QObject *parent)
    : ICapability(parent)
{
}

IMonitor::~IMonitor() = default;

IMotion::IMotion(QObject *parent)
    : ICapability(parent)
{
}

IMotion::~IMotion() = default;

IRegister::IRegister(QObject *parent)
    : ICapability(parent)
{
}

IRegister::~IRegister() = default;

ITerminal::ITerminal(QObject *parent)
    : ICapability(parent)
{
}

ITerminal::~ITerminal() = default;

} // namespace devicehub
