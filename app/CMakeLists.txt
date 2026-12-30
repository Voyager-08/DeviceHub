# 应用层逻辑抽成静态库,方便单元测试直接链接
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)
list(FILTER APP_SOURCES EXCLUDE REGEX "/main[.]cpp$")

add_library(devicehub_app STATIC ${APP_SOURCES})

target_include_directories(devicehub_app
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(devicehub_app
    PUBLIC
        devicehub_core
        Qt6::Widgets
)

# 主程序:只包含入口
qt_add_resources(APP_RESOURCES
    resources/resources.qrc
)

add_executable(devicehub
    main.cpp
    ${APP_RESOURCES}
)

target_link_libraries(devicehub
    PRIVATE devicehub_app spdlog::spdlog
)

if(WIN32)
    target_sources(devicehub PRIVATE resources/DeviceHub.rc)
    target_include_directories(devicehub PRIVATE resources)
    set_target_properties(devicehub PROPERTIES WIN32_EXECUTABLE TRUE)

    # 由 Qt6::Core 导入位置推导 Qt 的 bin 目录
    get_target_property(QT_BIN_DIR Qt6::Core IMPORTED_LOCATION)
    get_filename_component(QT_BIN_DIR "${QT_BIN_DIR}" DIRECTORY)

    # POST_BUILD 用 windeployqt 把 Qt 运行时部署到 exe 旁边
    if(EXISTS "${QT_BIN_DIR}/windeployqt.exe")
        if(CMAKE_GENERATOR_INSTANCE)
            set(_vc_env "VCINSTALLDIR=${CMAKE_GENERATOR_INSTANCE}/VC/")
        endif()
        add_custom_command(TARGET devicehub POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E env
                ${_vc_env}
                "PATH=${QT_BIN_DIR};$ENV{PATH}"
                "${QT_BIN_DIR}/windeployqt.exe"
                    --no-translations
                    --no-opengl-sw
                    "$<TARGET_FILE:devicehub>"
            COMMENT "Deploying Qt runtime with windeployqt..."
        )
    endif()
endif()
