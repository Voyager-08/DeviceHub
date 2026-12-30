cmake_minimum_required(VERSION 3.21)

# 在 project() 初始化编译器前加载清单工具链。
if(NOT CMAKE_TOOLCHAIN_FILE AND NOT DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    find_file(CMAKE_TOOLCHAIN_FILE vcpkg.cmake
        HINTS "$ENV{VCPKG_ROOT}" "$ENV{VCINSTALLDIR}/vcpkg"
        PATH_SUFFIXES scripts/buildsystems
        REQUIRED)
endif()

project(DeviceHub
    VERSION 0.1.0
    DESCRIPTION "万物皆可像 Linux 设备一样被连接监控"
    LANGUAGES CXX)

if(WIN32 AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    message(FATAL_ERROR "DeviceHub on Windows requires MSVC.")
endif()

include(GNUInstallDirs)

# 统一 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Qt 自动处理 moc/uic/rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 统一输出目录:可执行文件放 bin/,插件放 plugins/
set(DEVICEHUB_BIN_DIR    "${CMAKE_BINARY_DIR}/bin")
set(DEVICEHUB_PLUGIN_DIR "${CMAKE_BINARY_DIR}/plugins")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${DEVICEHUB_BIN_DIR}")
foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config} "${DEVICEHUB_BIN_DIR}")
endforeach()

# 定位 Qt6:优先环境变量 QTDIR,其次扫描常见安装目录
file(TO_CMAKE_PATH "$ENV{QTDIR}" _qt_dir)
if(WIN32)
    file(GLOB _qt_roots LIST_DIRECTORIES true "C:/Qt/*/msvc*_64")
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets HINTS "${_qt_dir}" ${_qt_roots})
find_package(spdlog CONFIG REQUIRED)

# ---- 部署辅助函数 ----

# 将插件模块部署到 <bin>/plugins,与 main.cpp 期望的运行时插件目录一致
function(devicehub_deploy_plugin target)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEVICEHUB_BIN_DIR}/plugins"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:${target}>" "${DEVICEHUB_BIN_DIR}/plugins/"
        COMMENT "Deploying plugin to bin/plugins"
        VERBATIM)
endfunction()

add_subdirectory(core)
add_subdirectory(app)
# 中间文件与插件输出目录分开,保证 plugins/ 下只有 .dll/.so
add_subdirectory(plugins "${CMAKE_BINARY_DIR}/plugins-build")

# 测试目录留待第 2 步接入,存在时再加入
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()
