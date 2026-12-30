# DeviceHub

Qt6/C++ 桌面软件,宗旨是「万物皆可像 Linux 设备一样被连接」。

统一用「传输层 + 设备 + 能力」三个概念描述任意设备;主窗口外壳固定,设备界面、仪表盘内容、插件设置页全部由插件提供。当前阶段只实现 Linux(SSH + 交互式终端),后续的串口、TCP、USB、Modbus、机械臂等全部以插件形式加入。

## 目录结构

```
DeviceHub/
├─ CMakeLists.txt
├─ CMakePresets.json
├─ vcpkg.json     # 第三方依赖清单
├─ core/          # DeviceHub SDK 共享库,只放接口与公共类型
├─ app/           # 主程序:管理器、存储、UI
├─ plugins/       # 插件,每个插件输出为独立动态库
│  ├─ mock/       # 开发用假插件(可通过 CMake 选项关闭)
│  └─ ssh/
├─ tests/         # 单元测试
└─ docs/
```

依赖方向:`plugins → core ← app`。`core` 即 SDK：主程序与插件链接同一个共享库实例。

## 构建依赖

- CMake 3.21+，Windows 使用 Ninja。中文 MSVC 环境推荐使用 CLion 自带的 CMake 4.1，避免旧版 CMake 误读头文件依赖提示。
- C++17 编译器（Windows 使用 Visual Studio 2022 或 Build Tools 的 MSVC v143 x64，Linux 使用 GCC/Clang）
- Qt 6（Core、Widgets、Test）
- vcpkg（Manifest 模式，首次配置时按 `vcpkg.json` 自动安装 spdlog 和 fmt）

### Qt6

Windows 下安装 Qt 6.5+ 的 MSVC 2022 64 位套件。在 PowerShell 中设置 `QTDIR`，版本号按实际安装调整。

```
$env:QTDIR = 'C:\Qt\6.12.1\msvc2022_64'
```

Linux 下用系统包:

```
sudo apt install qt6-base-dev qt6-serialport-dev
```

### vcpkg 与日志

Windows 可使用 Visual Studio 的 vcpkg 组件。独立安装时将 `VCPKG_ROOT` 指向包含 `scripts/buildsystems/vcpkg.cmake` 的目录。Qt 使用官方套件或 Linux 系统包，独立构建 SDK 无需 spdlog。

主程序通过 `qInstallMessageHandler` 将 Qt 日志转发给 spdlog，输出到标准输出和 Windows 调试器。插件可继续使用 Qt 日志接口。

## 构建

Windows 在 CLion 中使用名为 `MSVC 2022 x64` 的 Visual Studio 工具链，启用从 `CMakePresets.json` 导入的 `windows-debug` 和 `windows-release` 配置。命令行使用 VS 2022 x64 开发者终端，确保 `cl` 和 `ninja` 可用。若目录曾由其他生成器配置，请先移走旧构建目录。

```
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --test-dir cmake-build-debug --output-on-failure
```

Linux:

```
cmake --preset linux-debug
cmake --build --preset linux-debug
```

Windows 的 `windows-debug` 和 `windows-release` 预设分别使用 `cmake-build-debug/` 和 `cmake-build-release/`。Linux 使用 `build/<preset>/`。以下路径相对于各自的构建目录。

- 主程序位于 `bin/devicehub.exe`（Linux 为 `bin/devicehub`）
- 插件位于 `plugins/`
- CMake 配置时，vcpkg 自动将 spdlog 等依赖安装到 `vcpkg_installed/`
- SDK:`cmake --install` 可安装共享库、头文件及 `DeviceHubSDK` CMake package。


Mock 插件默认参与构建,发布时可关闭:

```
cmake --preset windows-release -DDEVICEHUB_BUILD_MOCK_PLUGIN=OFF
cmake --build --preset windows-release
```

## 换一台电脑构建

CMake 文件不含机器专属的绝对路径,换机器无需改任何配置,重新 configure 即可。

1. 按上文安装构建工具、vcpkg 和 Qt 6 套件。
2. Windows 按上文设置 `QTDIR`。主项目也会自动查找 `C:/Qt/*/msvc*_64`。Linux 使用系统 Qt 时无需设置。
3. 重新配置并构建。不要拷贝旧构建目录，其中的 `CMakeCache.txt` 缓存了原机器的编译器与绝对路径。

   ```
   cmake --preset windows-debug
   cmake --build --preset windows-debug
   ```

## DeviceHub SDK

SDK 可以脱离主程序单独构建和安装：

```powershell
cmake -S core -B build-sdk -DCMAKE_PREFIX_PATH="$env:QTDIR" -DCMAKE_INSTALL_PREFIX="$PWD/sdk-install"
cmake --build build-sdk --config Release
cmake --install build-sdk --config Release
```

外部插件通过 `find_package(DeviceHubSDK 0.1 CONFIG REQUIRED)` 和 `DeviceHubSDK::Core` 使用 SDK。最小模板及独立的动态加载/功能调用验证见 `examples/plugin-template/README.md`。

插件 SDK 的兼容约定：

- 当前 SDK 要求 Qt 6.2+、C++17。插件与宿主必须使用兼容的 Qt 版本、编译器及其 C++ 标准库 ABI，并匹配操作系统与 CPU 架构。Windows 上必须使用相同的 MSVC 工具集和构建配置。
- 对已发布接口不修改、删除或重排已有虚函数，也不改变其语义。兼容性扩展优先使用非虚 API；破坏性接口变更须提升插件 API 版本并使用新的 Qt 插件 IID，不能仅依靠 SDK 动态库版本号掩盖不兼容。
- SDK 保留跨设备通用能力接口（如终端、命令、文件传输、监视、寄存器与运动控制）。设备品牌/型号专属配置、标定及密钥管理等留在对应插件，不因增加插件而持续扩张核心接口。
