# 开发用 Mock 插件:不连接任何真实设备,用于验证整个框架
add_library(devicehub_plugin_mock MODULE
    MockPlugin.h
    MockPlugin.cpp
    MockDevice.h
    MockDevice.cpp
    MockTransport.h
    MockTransport.cpp
    MockTerminal.h
    MockTerminal.cpp
    metadata.json
)

target_include_directories(devicehub_plugin_mock PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(devicehub_plugin_mock
    PRIVATE
        devicehub_core
        Qt6::Widgets
)

devicehub_plugin_output(devicehub_plugin_mock)