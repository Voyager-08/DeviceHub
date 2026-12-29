#pragma once

#include <QtGlobal>

#if defined(DEVICEHUB_CORE_BUILDING)
#    define DEVICEHUB_CORE_EXPORT Q_DECL_EXPORT
#else
#    define DEVICEHUB_CORE_EXPORT Q_DECL_IMPORT
#endif
