# 基础篇 1.1 - Hello World

## 📖 本节内容

学习如何创建最简单的 CMake 项目，理解 CMake 的基本配置和构建流程。

## 🎯 学习目标

- 理解 CMake 项目的基本结构
- 掌握 `cmake_minimum_required()`、`project()`、`add_executable()` 指令
- 学会使用命令行构建 CMake 项目

## 📂 文件结构

```
.
├── CMakeLists.txt    # CMake配置文件
└── main.cpp          # C++源代码
```

## 🔍 CMake 核心指令解析

### 1. 指定最低版本要求

```cmake
cmake_minimum_required(VERSION 3.16)
```

这个指令告诉 CMake 系统需要使用哪个最低版本的 CMake 来处理这个项目。如果系统中安装的 CMake 版本低于这个要求，CMake 会报错并退出。

版本选择建议：
- **3.16+**: 支持现代 CMake 的大部分特性，包括 FetchContent 等
- **3.10+**: 较为通用的版本，大多数现代项目都兼容
- **3.5+**: 较老的版本，但兼容性最好

### 2. 定义项目

```cmake
project(HelloWorld LANGUAGES CXX)
```

`project()` 指令完成以下工作：
- 设置项目名称为 `HelloWorld`
- 检测并设置 C++ 编译器
- 创建一些内置变量：
  - `${PROJECT_NAME}`: 项目名称
  - `${PROJECT_SOURCE_DIR}`: 项目源码目录
  - `${PROJECT_BINARY_DIR}`: 构建目录
  - `${CMAKE_CXX_COMPILER_ID}`: 编译器ID
  - `${CMAKE_CXX_COMPILER_VERSION}`: 编译器版本

### 3. 设置 C++ 标准

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_EXTENSIONS OFF)
```

这三行配置确保项目使用 C++17 标准：
- `CMAKE_CXX_STANDARD`: 设置 C++ 标准版本（14, 17, 20, 23）
- `CMAKE_CXX_STANDARD_REQUIRED`: 设为 ON 表示必须使用指定标准
- `CMAKE_CXX_EXTENSIONS`: 设为 OFF 禁用编译器特定扩展，确保可移植性

### 4. 创建可执行文件

```cmake
add_executable(hello_world main.cpp)
```

`add_executable()` 指令：
- 创建一个名为 `hello_world` 的可执行目标
- 使用 `main.cpp` 作为源文件
- CMake 会自动编译源文件并链接成可执行文件

## 💻 构建与运行

### 步骤 1：创建构建目录

```bash
mkdir build
cd build
```

> **最佳实践**: 始终在源码目录外创建 `build` 目录进行构建，保持源码目录清洁。

### 步骤 2：配置项目

```bash
cmake ..
```

这个命令会：
1. 检测系统环境（编译器、操作系统等）
2. 读取 `CMakeLists.txt` 配置
3. 生成适合本地构建系统的文件（Makefile、Ninja 文件等）

输出示例：
```
-- The CXX compiler identification is GNU 11.4.0
-- Check for working CXX compiler: /usr/bin/c++
-- Check for working CXX compiler: /usr/bin/c++ - works
-- Detecting CXX compiler ABI info
-- Detecting CXX compile features
-- CXX feature: `std::execution_context` supports
-- Configuring done
-- Generating done
-- Build files have been written to: /workspace/build
```

### 步骤 3：编译项目

```bash
cmake --build .
```

或者使用：
```bash
make  # 如果使用 Make 作为构建系统
ninja # 如果使用 Ninja 作为构建系统
```

输出示例：
```
[ 50%] Building CXX object CMakeFiles/hello_world.dir/main.cpp.o
[100%] Linking CXX executable hello_world
[100%] Built target hello_world
```

### 步骤 4：运行程序

```bash
./hello_world
```

输出：
```
========================================
    欢迎来到 CMake C++ 精通之路！    
========================================

程序名称: Hello World
编译时间: 14:30:25
编译日期: Jan 15 2025
C++标准: 201703

消息: Hello, CMake World!

✅ CMake构建成功！
📚 现在可以开始学习更复杂的CMake项目了。
```

## 🔧 构建类型

CMake 支持多种构建类型：

| 构建类型 | 特点 | 用途 |
|---------|------|------|
| `Debug` | 包含调试信息，不优化 | 调试程序 |
| `Release` | 优化，不包含调试信息 | 发布版本 |
| `RelWithDebInfo` | 优化，包含调试信息 | 性能分析 |
| `MinSizeRel` | 最小化体积优化 | 嵌入式系统 |

指定构建类型：

```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(HelloWorld LANGUAGES CXX)

# C++标准配置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 创建可执行文件
add_executable(hello_world main.cpp)

# 打印配置信息
message(STATUS "")
message(STATUS "Hello World 项目配置")
message(STATUS "CMake 版本: ${CMAKE_VERSION}")
message(STATUS "C++ 编译器: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "=======================")
```

## 🎓 练习题

1. **修改程序**: 将问候语改成你自己的名字
2. **更改标准**: 尝试使用 C++14 或 C++20 标准
3. **添加文件**: 创建新的源文件并添加到项目中

## ✅ 常见问题

### Q: 编译时找不到编译器？
A: 确保已安装 C++ 编译器（GCC/Clang/MSVC）

### Q: 构建失败，提示 "Could not find CMake"?
A: 确保已正确安装 CMake，并添加到系统 PATH

### Q: 如何清理构建产物？
A: 删除 `build` 目录，或在 build 目录下运行 `make clean`

## ➡️ 下一步

完成本节后，继续学习 [1.2 基本概念](./1.2-concepts/README.md)，了解 CMake 的核心概念。
