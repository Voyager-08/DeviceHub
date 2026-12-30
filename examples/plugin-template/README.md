# DeviceHub 插件模板

这是一个独立 CMake 消费者示例：通过已安装的 `DeviceHubSDK` 编译插件，再由独立 smoke test 动态加载插件、创建设备并调用连接接口。

先单独构建并安装 SDK：

```powershell
cmake -S core -B build-sdk -DCMAKE_PREFIX_PATH="$env:QTDIR" -DCMAKE_INSTALL_PREFIX="$PWD/sdk-install"
cmake --build build-sdk --config Release
cmake --install build-sdk --config Release
```

再配置、构建和运行独立插件项目：

```powershell
cmake -S examples/plugin-template -B build-plugin-template -DCMAKE_PREFIX_PATH="$PWD/sdk-install;$env:QTDIR"
cmake --build build-plugin-template --config Release
if ($env:OS -eq 'Windows_NT') { $env:PATH = "$env:QTDIR\bin;$env:PATH" }
ctest --test-dir build-plugin-template -C Release --output-on-failure
```

第三方项目的 CMake 用法：

```cmake
find_package(DeviceHubSDK 0.1 CONFIG REQUIRED)
target_link_libraries(my_plugin PRIVATE DeviceHubSDK::Core)
```

插件需使用与 DeviceHub 主程序兼容的 Qt 6、编译器/标准库 ABI 和目标架构；参见仓库 README 中的 SDK 兼容约定。
