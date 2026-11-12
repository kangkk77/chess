## 1. 版本标准

| 项目 | 标准 |
|---|---|
| 操作系统 | Windows 10（1809 及以后）或 Windows 11，64 位 x86 处理器 |
| 语言标准 | C++17 |
| Qt | 6.11.x（小版本一致即可，补丁号不要求相同） |
| 编译器 | MinGW 13.1.0 64 位，随 Qt 安装器一起安装 |
| 构建工具 | CMake 加 Ninja，随 Qt 安装器一起安装 |
| 开发工具 | Qt Creator，随 Qt 安装器一起安装 |
| 版本管理 | Git for Windows |
| 用到的 Qt 模块 | Widgets（界面）、Network（大模型玩家） |

全组统一用 MinGW，**不要用 MSVC**。两者对中文源码的默认处理不同，混用会出现一个人能编译、另一个人乱码的情况。

## 2. Windows 安装步骤

### 2.1 安装 Git

从 <https://git-scm.com/download/win> 下载安装，选项全部保持默认。

### 2.2 安装 Qt

1. 在 <https://www.qt.io> 注册一个 Qt 账号（免费），安装时要登录。
2. 下载在线安装器 `qt-online-installer-windows-x64-online.exe`。
3. 运行安装器。安装路径用 `C:\Qt`，**路径里不能有中文和空格**。
4. 在组件选择页勾选下面这些，其余都不用勾：

| 位置 | 勾选项 |
|---|---|
| Qt → Qt 6.11.x | MinGW 13.1.0 64-bit |
| Qt → Build Tools（旧版安装器叫 Developer and Designer Tools） | MinGW 13.1.0 64-bit、CMake、Ninja |
| Qt Creator | Qt Creator |

不需要勾选 MSVC、Android、WebAssembly、Sources 和各种附加库。安装后大约占用几个 G。

**下载很慢时**可以换国内镜像。在安装器所在目录打开命令行，运行：

```
.\qt-online-installer-windows-x64-online.exe --mirror https://mirrors.ustc.edu.cn/qtproject
```

镜像不保证一直可用。如果组件列表不完整或下载失败，换成清华镜像 `https://mirrors.tuna.tsinghua.edu.cn/qt`，或者去掉 `--mirror` 用默认源。

### 2.3 设置 Qt Creator

打开 Qt Creator，进入"编辑 → Preferences → 文本编辑器 → 行为"：

- 默认编码：`UTF-8`
- UTF-8 BOM：`总是删除`
- 默认行尾：`Unix (LF)`

## 3. 验证环境

每个人装好后都要跑通下面这个程序，再开始写项目代码。

在一个**路径不含中文和空格**的位置（例如 `D:\code\hello`）新建两个文件。

`CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(hello main.cpp)
target_link_libraries(hello PRIVATE Qt6::Widgets Qt6::Network)
```

`main.cpp`：

```cpp
#include <QApplication>
#include <QDebug>
#include <QLabel>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    qDebug() << "Qt 版本:" << QT_VERSION_STR;
    QLabel label("环境配置成功：車 馬 炮");
    label.resize(320, 120);
    label.setAlignment(Qt::AlignCenter);
    label.show();
    return app.exec();
}
```

用 Qt Creator 的"文件 → 打开文件或项目"打开 `CMakeLists.txt`，构建套件选"Desktop Qt 6.11.x MinGW 64-bit"，点左下角的运行按钮。

通过标准：

- 弹出一个窗口，里面的中文和"車 馬 炮"显示正常，没有乱码。
- 底部"应用程序输出"里打印出 `Qt 版本: 6.11.x`。

这个示例已在 macOS（Qt 6.11.1）上编译运行通过，Windows 上还没有人验证过，第一个装好的同学请把结果告诉大家。

## 4. 编码约定

这些约定是为了让同一份代码在所有人的电脑上表现一致。

1. **源码一律 UTF-8、不带 BOM**。棋子名称等中文会直接写在源码里，编码不统一就会乱码。
2. **换行符统一为 LF**。仓库里的 `.gitattributes` 已经做了设置，不需要手动处理。
3. **调试输出用 `qDebug()`**，不要用 `std::cout` 打印中文，Windows 控制台会乱码。
4. **读写文件用 `QFile`**，路径分隔符一律写 `/`。标准库的文件流在 Windows 上打开中文路径容易失败。
5. **每个用到的标准库头文件都要自己 `#include`**。不同编译器的头文件互相包含的情况不同，漏写时可能在一台电脑上能编译，换一台就报错。
6. **不提交构建产物和个人配置**。编译目录、`CMakeLists.txt.user` 已写进 `.gitignore`。
7. **大模型的 key 不写进源码，不提交到仓库**。
8. **项目存放路径不含中文和空格**。Windows 用户名是中文的同学，不要把项目放在"文档"或"桌面"下。

## 附：Mac 开发

Mac 上用系统自带的 Apple Clang 编译，其余和 Windows 一致。

1. 安装命令行工具：`xcode-select --install`
2. 用 Homebrew 安装：`brew install qt cmake ninja`
3. 用第 3 节的程序验证环境。可以装 Qt Creator，也可以在命令行里构建：

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/hello
```

Homebrew 装的是最新版 Qt，可能比 6.11 新。只要不用新版本才有的接口就没有影响。

在 Mac 上写的代码，每个里程碑结束前必须在 Windows 上编译并跑通一遍。
