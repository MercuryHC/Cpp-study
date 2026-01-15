# 高级篇 4.1 - 条件编译

## 📖 本节内容

学习 CMake 中的条件编译，包括平台检测、编译器检测和构建类型判断。

## 🎯 学习目标

- 掌握 `if()` 条件语句的使用
- 检测并响应不同的操作系统
- 检测并响应不同的编译器
- 根据构建类型调整编译选项

## 📂 文件结构

```
4.1-conditional/
├── CMakeLists.txt          # CMake配置
└── conditional_demo.cpp    # 演示程序
```

## 🔍 条件语句语法

```cmake
if(<condition>)
    # 条件为真时执行
elseif(<condition>)  # 可选
    # 第二个条件为真时执行
else()               # 可选
    # 所有条件都不满足时执行
endif()
```

### 常用条件判断

| 条件 | 说明 |
|-----|------|
| `WIN32` | Windows 系统 |
| `UNIX` | Unix/Linux/macOS 系统 |
| `APPLE` | Apple macOS 系统 |
| `CMAKE_BUILD_TYPE STREQUAL "Debug"` | Debug 构建 |
| `CMAKE_CXX_COMPILER_ID STREQUAL "GCC"` | GCC 编译器 |

## 💻 构建与运行

```bash
cd 04-advanced/4.1-conditional
mkdir build && cd build

# Debug 构建
cmake .. -DCMAKE_BUILD_TYPE=Debug -DENABLE_FEATURE_X=ON
cmake --build .
./conditional_demo

# Release 构建
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./conditional_demo
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(ConditionalDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 构建类型条件
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug 模式")
    add_compile_definitions(ENABLE_DEBUG_LOGGING)
endif()

# 平台条件
if(WIN32)
    message(STATUS "Windows 平台")
    add_compile_definitions(PLATFORM_WINDOWS)
elseif(UNIX AND NOT APPLE)
    message(STATUS "Linux 平台")
    add_compile_definitions(PLATFORM_LINUX)
elseif(APPLE)
    message(STATUS "macOS 平台")
    add_compile_definitions(PLATFORM_MACOS)
endif()

# 编译器条件
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-Wall -Wextra)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(/W4)
endif()

# 功能选项
option(ENABLE_FEATURE_X "启用功能X" ON)
if(ENABLE_FEATURE_X)
    add_compile_definitions(ENABLE_FEATURE_X)
endif()

add_executable(conditional_demo conditional_demo.cpp)
```

## ➡️ 下一步

继续学习 [4.2 外部库查找](./4.2-find-package/README.md)
