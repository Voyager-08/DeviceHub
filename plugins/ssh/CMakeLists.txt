# SSH 插件:第 1 步仅生成空的动态插件模块,真正的实现见后续步骤
add_library(devicehub_plugin_ssh MODULE
    SshPlugin.h
    SshPlugin.cpp
    metadata.json
)

target_link_libraries(devicehub_plugin_ssh
    PRIVATE
        devicehub_core
        Qt6::Core
)

devicehub_plugin_output(devicehub_plugin_ssh)