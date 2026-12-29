cmake_minimum_required(VERSION 3.21)

project(DeviceHub
    VERSION 0.1.0
    DESCRIPTION "万物皆可像 Linux 设备一样被连接监控"
    LANGUAGES CXX)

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
if(NOT Qt6_DIR AND NOT DEFINED CMAKE_PREFIX_PATH)
    set(_qt_roots "$ENV{QTDIR}")
    file(GLOB _qt_glob LIST_DIRECTORIES true "C:/Qt/*/*")
    list(APPEND _qt_roots ${_qt_glob})
    foreach(_qt IN LISTS _qt_roots)
        if(EXISTS "${_qt}/lib/cmake/Qt6/Qt6Config.cmake")
            set(CMAKE_PREFIX_PATH "${_qt}")
            break()
        endif()
    endforeach()
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets)

# ---- 部署辅助函数 ----

# 复制 MinGW 运行时 DLL 到目标输出目录。
# msys64 下的 windeployqt 不会自动带上 libstdc++/libgcc/libwinpthread,
# 缺失时双击 exe 会报 0xC0000139 (找不到入口点)。
function(devicehub_deploy_mingw_runtime target)
    if(WIN32 AND MINGW)
        get_filename_component(_compiler_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
        set(_runtime_dlls
            "${_compiler_bin}/libstdc++-6.dll"
            "${_compiler_bin}/libwinpthread-1.dll"
        )
        file(GLOB _libgcc_dll "${_compiler_bin}/libgcc_s_*-1.dll")
        if(_libgcc_dll)
            list(APPEND _runtime_dlls ${_libgcc_dll})
        endif()
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${_runtime_dlls} "$<TARGET_FILE_DIR:${target}>"
            COMMENT "Deploying MinGW runtime DLLs"
            VERBATIM)
    endif()
endfunction()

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