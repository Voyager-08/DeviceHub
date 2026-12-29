cmake_minimum_required(VERSION 3.21)

project(DeviceHubPluginTemplate LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(DeviceHubSDK 0.1 CONFIG REQUIRED)
find_package(Qt6 6.2 REQUIRED COMPONENTS Core)

add_library(devicehub_template_plugin MODULE
    TemplatePlugin.h
    TemplatePlugin.cpp
    metadata.json
)
target_link_libraries(devicehub_template_plugin
    PRIVATE
        DeviceHubSDK::Core
        Qt6::Core
)
set_target_properties(devicehub_template_plugin PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
)

add_executable(devicehub_template_smoke smoke.cpp)
target_link_libraries(devicehub_template_smoke
    PRIVATE
        DeviceHubSDK::Core
        Qt6::Core
)
set_target_properties(devicehub_template_smoke PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
)

if(WIN32)
    add_custom_command(TARGET devicehub_template_smoke POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:DeviceHubSDK::Core>"
            "$<TARGET_FILE_DIR:devicehub_template_smoke>"
        VERBATIM
    )
endif()

enable_testing()
add_test(NAME devicehub_template_loads_plugin
    COMMAND devicehub_template_smoke "$<TARGET_FILE:devicehub_template_plugin>"
)
