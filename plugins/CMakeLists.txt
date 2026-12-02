# 插件统一输出到 ${CMAKE_BINARY_DIR}/plugins
function(devicehub_plugin_output target)
    set_target_properties(${target} PROPERTIES
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY "${DEVICEHUB_PLUGIN_DIR}"
        RUNTIME_OUTPUT_DIRECTORY "${DEVICEHUB_PLUGIN_DIR}"
    )
    foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
        set_target_properties(${target} PROPERTIES
            LIBRARY_OUTPUT_DIRECTORY_${config} "${DEVICEHUB_PLUGIN_DIR}"
            RUNTIME_OUTPUT_DIRECTORY_${config} "${DEVICEHUB_PLUGIN_DIR}"
        )
    endforeach()
endfunction()

# Mock 插件只在开发构建中编译
option(DEVICEHUB_BUILD_MOCK_PLUGIN "Build the mock plugin for development" ON)

if(DEVICEHUB_BUILD_MOCK_PLUGIN)
    add_subdirectory(mock)
endif()

add_subdirectory(ssh)