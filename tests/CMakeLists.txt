find_package(Qt6 REQUIRED COMPONENTS Test)

set(DEVICEHUB_TEST_PLUGIN_DIR "${CMAKE_BINARY_DIR}/test-plugins")
set(DEVICEHUB_MOCK_PLUGIN_DIR "${CMAKE_SOURCE_DIR}/plugins/mock")

# 测试插件统一输出到 test-plugins,避免污染主程序的 plugins 目录
function(devicehub_test_plugin target)
    set_target_properties(${target} PROPERTIES
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY "${DEVICEHUB_TEST_PLUGIN_DIR}"
        RUNTIME_OUTPUT_DIRECTORY "${DEVICEHUB_TEST_PLUGIN_DIR}"
    )
    foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
        set_target_properties(${target} PROPERTIES
            LIBRARY_OUTPUT_DIRECTORY_${config} "${DEVICEHUB_TEST_PLUGIN_DIR}"
            RUNTIME_OUTPUT_DIRECTORY_${config} "${DEVICEHUB_TEST_PLUGIN_DIR}"
        )
    endforeach()
endfunction()

# 复用 devicehub_app 的测试:统一编译宏、库与 mock 插件依赖
function(devicehub_app_test target)
    target_compile_definitions(${target} PRIVATE
        DEVICEHUB_TEST_PLUGIN_DIR="${DEVICEHUB_TEST_PLUGIN_DIR}"
        DEVICEHUB_TEST_TEMP_DIR="${CMAKE_CURRENT_BINARY_DIR}/tmp"
    )
    target_link_libraries(${target} PRIVATE
        devicehub_app
        Qt6::Test
    )
    add_dependencies(${target} devicehub_mock_plugin)
endfunction()

# offscreen GUI 集成测试环境。
# windeployqt 不部署 offscreen 平台插件,需从 Qt 安装目录的 plugins 加载。
function(devicehub_offscreen_test target)
    get_target_property(_qt_core Qt6::Core IMPORTED_LOCATION)
    get_filename_component(_qt_bin "${_qt_core}" DIRECTORY)
    get_filename_component(_qt_root "${_qt_bin}" DIRECTORY)
    set_tests_properties(${target} PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${_qt_root}/plugins"
    )
endfunction()

# Mock 插件源码与开发版共用 plugins/mock
add_library(devicehub_mock_plugin MODULE
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockPlugin.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockPlugin.cpp"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/metadata.json"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTransport.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTransport.cpp"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTerminal.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTerminal.cpp"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockDevice.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockDevice.cpp"
)
target_include_directories(devicehub_mock_plugin PRIVATE
    "${DEVICEHUB_MOCK_PLUGIN_DIR}"
)
target_link_libraries(devicehub_mock_plugin PRIVATE
    devicehub_core
    Qt6::Widgets
)
devicehub_test_plugin(devicehub_mock_plugin)

# API 版本不兼容的插件
add_library(devicehub_bad_version_plugin MODULE
    mock/plugin/BadVersionPlugin.h
    mock/plugin/BadVersionPlugin.cpp
    mock/plugin/metadata_bad.json
)
target_include_directories(devicehub_bad_version_plugin PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/mock/plugin"
)
target_link_libraries(devicehub_bad_version_plugin PRIVATE
    devicehub_core
    Qt6::Core
)
devicehub_test_plugin(devicehub_bad_version_plugin)

# core 单元测试
add_executable(devicehub_tests
    tst_core.cpp
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTransport.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTransport.cpp"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTerminal.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockTerminal.cpp"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockDevice.h"
    "${DEVICEHUB_MOCK_PLUGIN_DIR}/MockDevice.cpp"
)
target_include_directories(devicehub_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/plugins"
)
target_link_libraries(devicehub_tests PRIVATE
    devicehub_core
    Qt6::Test
)
add_test(NAME devicehub_tests COMMAND devicehub_tests)

# 插件管理器测试
add_executable(devicehub_plugin_tests tst_plugin_manager.cpp)
devicehub_app_test(devicehub_plugin_tests)
add_dependencies(devicehub_plugin_tests devicehub_bad_version_plugin)
add_test(NAME devicehub_plugin_tests COMMAND devicehub_plugin_tests)

# 设备配置与 DeviceManager 测试
add_executable(devicehub_device_tests tst_device_manager.cpp)
devicehub_app_test(devicehub_device_tests)
add_test(NAME devicehub_device_tests COMMAND devicehub_device_tests)

# 设备页 GUI 集成测试(offscreen)
add_executable(devicehub_devices_tests tst_devices_page.cpp)
devicehub_app_test(devicehub_devices_tests)
add_test(NAME devicehub_devices_tests COMMAND devicehub_devices_tests)
devicehub_offscreen_test(devicehub_devices_tests)

# 仪表盘内置卡片测试
add_executable(devicehub_cards_tests tst_cards.cpp)
target_link_libraries(devicehub_cards_tests PRIVATE
    devicehub_app
    Qt6::Test
)
add_test(NAME devicehub_cards_tests COMMAND devicehub_cards_tests)
devicehub_offscreen_test(devicehub_cards_tests)

# 仪表盘页集成测试(offscreen)
add_executable(devicehub_dashboard_tests tst_dashboard_page.cpp)
devicehub_app_test(devicehub_dashboard_tests)
add_test(NAME devicehub_dashboard_tests COMMAND devicehub_dashboard_tests)
devicehub_offscreen_test(devicehub_dashboard_tests)

# Qt Test 不随主程序部署，运行测试时使用本次构建选中的 Qt。
if(WIN32)
    get_property(_tests DIRECTORY PROPERTY TESTS)
    string(REPLACE ";" "\\;" _path "$ENV{PATH}")
    set_property(TEST ${_tests} APPEND PROPERTY ENVIRONMENT
        "PATH=$<TARGET_FILE_DIR:Qt6::Test>\\;${_path}")
endif()
