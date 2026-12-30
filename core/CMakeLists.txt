cmake_minimum_required(VERSION 3.21)

set(CMAKE_AUTOMOC ON)

# core 也可作为独立源码目录配置、构建和安装。
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(DeviceHubSDK VERSION 0.1.0 LANGUAGES CXX)
    if(WIN32 AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        message(FATAL_ERROR "DeviceHubSDK on Windows requires MSVC.")
    endif()
    include(GNUInstallDirs)
    find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets)
endif()

include(CMakePackageConfigHelpers)

# 核心接口层:共享库,供主程序和插件共用同一份 Qt 元对象与公共类型实现。
add_library(devicehub_core SHARED
    include/devicehub/Export.h
    include/devicehub/Version.h
    include/devicehub/Types.h
    include/devicehub/Dashboard.h
    include/devicehub/ITransport.h
    include/devicehub/IDevice.h
    include/devicehub/ICapability.h
    include/devicehub/IPlugin.h
    include/devicehub/capabilities/ITerminal.h
    include/devicehub/capabilities/ICommand.h
    include/devicehub/capabilities/IFileTransfer.h
    include/devicehub/capabilities/IMonitor.h
    include/devicehub/capabilities/IRegister.h
    include/devicehub/capabilities/IMotion.h
    src/Version.cpp
    src/Types.cpp
    src/Interfaces.cpp
)

target_include_directories(devicehub_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

add_library(DeviceHubSDK::Core ALIAS devicehub_core)

# 接口里有 QWidget/QIcon,core 需要链接 Qt Widgets
target_link_libraries(devicehub_core
    PUBLIC
        Qt6::Core
        Qt6::Widgets
)

target_compile_features(devicehub_core PUBLIC cxx_std_17)

target_compile_definitions(devicehub_core PRIVATE
    DEVICEHUB_CORE_BUILDING
    DEVICEHUB_VERSION="${PROJECT_VERSION}"
)

set_target_properties(devicehub_core PROPERTIES
    EXPORT_NAME Core
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
)

set(DEVICEHUB_SDK_CMAKE_INSTALL_DIR
    "${CMAKE_INSTALL_LIBDIR}/cmake/DeviceHubSDK")

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/DeviceHubSDKConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/DeviceHubSDKConfig.cmake"
    INSTALL_DESTINATION "${DEVICEHUB_SDK_CMAKE_INSTALL_DIR}"
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/DeviceHubSDKConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

install(TARGETS devicehub_core
    EXPORT DeviceHubSDKTargets
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)
install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
install(EXPORT DeviceHubSDKTargets
    FILE DeviceHubSDKTargets.cmake
    NAMESPACE DeviceHubSDK::
    DESTINATION "${DEVICEHUB_SDK_CMAKE_INSTALL_DIR}"
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/DeviceHubSDKConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/DeviceHubSDKConfigVersion.cmake"
    DESTINATION "${DEVICEHUB_SDK_CMAKE_INSTALL_DIR}"
)
