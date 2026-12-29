# DeviceHub

Qt6/C++ 桌面软件,宗旨是「万物皆可像 Linux 设备一样被连接」。

统一用「传输层 + 设备 + 能力」三个概念描述任意设备;主窗口外壳固定,设备界面、仪表盘内容、插件设置页全部由插件提供。当前阶段只实现 Linux(SSH + 交互式终端),后续的串口、TCP、USB、Modbus、机械臂等全部以插件形式加入。

## 目录结构

```
DeviceHub/
├─ CMakeLists.txt
├─ CMakePresets.json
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

- CMake 3.21+
- C++17 编译器(Windows 用 MinGW 或 MSVC,Linux 用 GCC/Clang)
- Qt 6(Core、Widgets;后续步骤还需要 Network、SerialPort、SerialBus)
- libssh2(仅 SSH 插件使用,后续步骤引入)

### Qt6

Windows 下安装 Qt 6.5+ 的 MinGW 或 MSVC 套件即可。把 `QTDIR` 环境变量指向 Qt 套件目录,例如:

```
set QTDIR=C:\Qt\<Qt版本>\mingw_64
```

Linux 下用系统包:

```
sudo apt install qt6-base-dev qt6-serialport-dev
```

### libssh2

通过 vcpkg:

```
vcpkg install libssh2
```

或 Linux 系统包:

```
sudo apt install libssh2-1-dev
```

## 构建

Windows(MinGW):

```
cmake --preset windows-debug -DCMAKE_PREFIX_PATH=%QTDIR%
cmake --build --preset windows-debug
```

Linux:

```
cmake --preset linux-debug
cmake --build --preset linux-debug
```

产物:

- 主程序:`build/<preset>/bin/devicehub.exe`(Linux 为 `devicehub`)
- 插件:`build/<preset>/plugins/`
- SDK:`cmake --install` 可安装共享库、头文件及 `DeviceHubSDK` CMake package。


Mock 插件默认参与构建,发布时可关闭:

```
cmake --preset windows-release -DDEVICEHUB_BUILD_MOCK_PLUGIN=OFF
```

## 换一台电脑构建

CMake 文件不含机器专属的绝对路径,换机器无需改任何配置,重新 configure 即可。

1. 安装依赖:CMake 3.21+、C++17 编译器、Qt 6 套件。
2. 设置 `QTDIR` 指向 Qt 安装目录(Windows 推荐用 Qt 自带的 MinGW 套件):

   ```
   set QTDIR=C:\Qt\<Qt版本>\mingw_64
   ```

   Linux 用系统 Qt 时无需设置,Preset 已按平台选择生成器。
3. 重新配置并构建(不要拷贝旧的 `build/` 目录,其中的 `CMakeCache.txt` 缓存了原机器的编译器与绝对路径):

   ```
   cmake --preset windows-debug
   cmake --build --preset windows-debug
   ```

不设置 `QTDIR` 也可以:根 `CMakeLists.txt` 会自动扫描 `C:/Qt/*/*` 下的常见 Qt 安装位置作为兜底(Linux 上请显式设置 `QTDIR` 或 `CMAKE_PREFIX_PATH`)。

## DeviceHub SDK

SDK 可以脱离主程序单独构建和安装：

```powershell
cmake -S core -B build-sdk -DCMAKE_PREFIX_PATH="$env:QTDIR" -DCMAKE_INSTALL_PREFIX="$PWD/sdk-install"
cmake --build build-sdk
cmake --install build-sdk
```

外部插件通过 `find_package(DeviceHubSDK 0.1 CONFIG REQUIRED)` 和 `DeviceHubSDK::Core` 使用 SDK。最小模板及独立的动态加载/功能调用验证见 `examples/plugin-template/README.md`。

插件 SDK 的兼容约定：

- 当前 SDK 要求 Qt 6.2+、C++17；插件与宿主必须使用兼容的 Qt 版本、编译器及其 C++ 标准库 ABI，并匹配操作系统与 CPU 架构。Windows 上还必须使用相同的 MSVC 工具集或兼容的 MinGW 工具链。
- 对已发布接口不修改、删除或重排已有虚函数，也不改变其语义。兼容性扩展优先使用非虚 API；破坏性接口变更须提升插件 API 版本并使用新的 Qt 插件 IID，不能仅依靠 SDK 动态库版本号掩盖不兼容。
- SDK 保留跨设备通用能力接口（如终端、命令、文件传输、监视、寄存器与运动控制）。设备品牌/型号专属配置、标定及密钥管理等留在对应插件，不因增加插件而持续扩张核心接口。