# 初级篇 2.1 - 多源文件编译

## 📖 本节内容

学习如何在 CMake 项目中管理多个源文件，包括头文件和实现文件的组织。

## 🎯 学习目标

- 掌握 `set()` 指令管理源文件列表
- 学会使用 `file(GLOB)` 自动收集源文件
- 理解头文件和源文件的包含关系
- 了解 `target_include_directories()` 的使用场景

## 📂 文件结构

```
.
├── CMakeLists.txt    # CMake配置文件
├── main.cpp          # 主程序入口
├── math_utils.h      # 数学工具库头文件
└── math_utils.cpp    # 数学工具库实现
```

## 🔍 核心概念详解

### 1. 源文件管理

#### 方法1：显式列出源文件

```cmake
set(SOURCES
    main.cpp
    math_utils.cpp
    math_utils.h
)

add_executable(multi_source_demo ${SOURCES})
```

优点：
- 文件列表清晰明确
- 可以精确控制哪些文件被编译
- CMakeLists.txt 可读性好

#### 方法2：使用 GLOB 自动收集

```cmake
file(GLOB SOURCES "${CMAKE_SOURCE_DIR}/*.cpp")

add_executable(multi_source_demo ${SOURCES})
```

优点：
- 添加新文件时无需修改 CMakeLists.txt
- 适合源文件经常变化的实验性项目

缺点：
- 新文件可能不会自动被检测到
- 可能意外包含不需要的文件

### 2. 目录结构组织

```
项目根目录/
├── CMakeLists.txt
├── include/           # 头文件目录
│   └── math_utils.h
├── src/              # 源文件目录
│   ├── main.cpp
│   └── math_utils.cpp
└── build/
```

此时需要配置包含目录：

```cmake
# 为目标添加头文件搜索路径
target_include_directories(multi_source_demo PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)
```

## 💻 构建与运行

```bash
cd 02-beginner/2.1-multiple-sources
mkdir build && cd build
cmake ..
cmake --build .
./multi_source_demo
```

输出示例：
```
========================================
    多源文件项目演示 - 数学工具库    
========================================

📊 基本运算测试:
  10 + 5 = 15
  10 - 5 = 5
  10 × 5 = 50
  10 ÷ 5 = 2

🔍 最大值/最小值测试:
  max(100, 200) = 200
  min(100, 200) = 100

🔢 阶乘计算测试:
  0! = 1
  1! = 1
  2! = 2
  ...
  10! = 3628800

✨ 素数判断测试 (1-20):
  素数: 2, 3, 5, 7, 11, 13, 17, 19

✅ 多源文件项目演示完成！
```

## 📊 多文件项目依赖关系

```mermaid
graph TD
    A[main.cpp] --> B[math_utils.h]
    B --> C[math_utils.cpp]
    A --> D[iostream]
    A --> E[vector]
    
    F[math_utils.h] --> G[stdexcept]
    F --> H[cmath]
    
    C --> B
    
    style A fill:#e3f2fd,stroke:#1976d2
    style B fill:#fff3e0,stroke:#e65100
    style C fill:#e8f5e9,stroke:#388e3c
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(MultiSourceDemo LANGUAGES CXX)

# C++标准配置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 源文件列表
set(SOURCES
    main.cpp
    math_utils.cpp
    math_utils.h
)

# 创建可执行文件
add_executable(multi_source_demo ${SOURCES})

# 如果有单独的include目录
# target_include_directories(multi_source_demo PRIVATE
#     ${CMAKE_SOURCE_DIR}/include
# )
```

## 🎓 练习题

1. **添加新函数**: 在 math_utils 中添加平方根计算函数
2. **分离目录**: 将头文件移到 include 目录，修改 CMakeLists.txt
3. **递归查找**: 使用 `file(GLOB_RECURSE)` 收集所有子目录的源文件

## ✅ 常见问题

### Q: 头文件找不到？
A: 确保正确设置了 `target_include_directories()`

### Q: 如何排除某些文件？
A: 在源文件列表中手动排除或使用过滤逻辑

### Q: GLOB 收集不到新文件？
A: 需要重新运行 cmake 配置

## ➡️ 下一步

继续学习 [2.2 静态库](./2.2-static-library/README.md)，了解如何将代码编译为库。
