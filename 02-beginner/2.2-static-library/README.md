# 初级篇 2.2 - 静态库创建与使用

## 📖 本节内容

学习如何在 CMake 中创建静态库，并将库链接到可执行文件。

## 🎯 学习目标

- 掌握 `add_library()` 创建静态库
- 理解 `target_include_directories()` 的访问权限（PUBLIC/PRIVATE）
- 学会使用 `target_link_libraries()` 链接库
- 理解静态库的特点和适用场景

## 📂 文件结构

```
2.2-static-library/
├── CMakeLists.txt       # CMake配置
├── lib/                 # 库目录
│   ├── logger.h         # 库头文件
│   ├── logger.cpp       # 库实现
│   └── liblogger.a      # 编译生成的静态库
└── src/                 # 主程序目录
    └── main.cpp         # 主程序源码
```

## 🔍 核心概念详解

### 1. 创建静态库

```cmake
add_library(logger STATIC
    ${CMAKE_SOURCE_DIR}/lib/logger.cpp
    ${CMAKE_SOURCE_DIR}/lib/logger.h
)
```

`add_library()` 指令：
- 第一个参数是目标名称（不是文件名）
- `STATIC` 表示创建静态库
- 可以指定多个源文件

生成的静态库文件：
- **Linux/macOS**: `liblogger.a`
- **Windows**: `logger.lib`

### 2. 包含目录配置

```cmake
target_include_directories(logger PUBLIC
    ${CMAKE_SOURCE_DIR}/lib
)
```

`target_include_directories()` 为库目标添加头文件搜索路径：
- `PUBLIC`: 包含目录对库本身和链接该库的目标都可见
- `PRIVATE`: 包含目录只对库本身可见
- `INTERFACE`: 包含目录只对链接该库的目标可见

### 3. 链接库到可执行文件

```cmake
add_executable(static_demo main.cpp)
target_link_libraries(static_demo PRIVATE logger)
```

`target_link_libraries()` 将库链接到目标：
- `PRIVATE`: 库只用于目标的实现细节，不传递给下游目标
- `PUBLIC`: 库既用于目标的实现，也需要被下游目标链接
- `INTERFACE`: 库只被下游目标使用

### 4. 静态库 vs 动态库

| 特性 | 静态库 | 动态库 |
|-----|-------|-------|
| 文件扩展名 | `.a` / `.lib` | `.so` / `.dll` |
| 链接时机 | 编译时 | 运行时 |
| 可执行文件大小 | 较大 | 较小 |
| 更新方便性 | 需要重新编译 | 可单独更新 |
| 内存占用 | 每个进程独立 | 共享内存 |

## 💻 构建与运行

```bash
cd 02-beginner/2.2-static-library
mkdir build && cd build
cmake ..
cmake --build .
./static_demo
```

输出示例：
```
========================================
    静态库使用演示 - 日志系统    
========================================

[2025-01-15 14:30:25] [INFO] [APP] 程序启动
[2025-01-15 14:30:25] [INFO] [APP] 这是一条普通信息
[2025-01-15 14:30:25] [WARNING] [APP] 这是一条警告信息
[2025-01-15 14:30:25] [ERROR] [APP] 这是一条错误信息

[2025-01-15 14:30:25] [INFO] [APP] 程序正常退出
```

## 📊 静态库构建流程

```mermaid
graph TD
    A[logger.cpp] --> B[编译器]
    C[logger.h] --> B
    B --> D[目标文件 logger.o]
    D --> E[归档器 ar]
    E --> F[静态库 liblogger.a]
    
    G[main.cpp] --> H[编译器]
    H --> I[目标文件 main.o]
    I --> J[链接器]
    F --> J
    J --> K[可执行文件 static_demo]
    
    style F fill:#c8e6c9,stroke:#388e3c
    style K fill:#e3f2fd,stroke:#1976d2
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(StaticLibraryDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 创建静态库
add_library(logger STATIC
    ${CMAKE_SOURCE_DIR}/lib/logger.cpp
    ${CMAKE_SOURCE_DIR}/lib/logger.h
)

target_include_directories(logger PUBLIC
    ${CMAKE_SOURCE_DIR}/lib
)

# 创建可执行文件
add_executable(static_demo ${CMAKE_SOURCE_DIR}/src/main.cpp)

# 链接静态库
target_link_libraries(static_demo PRIVATE logger)
```

## 🎓 练习题

1. **修改日志级别**: 添加设置日志级别的函数
2. **添加新库**: 创建一个新的静态库并链接到项目
3. **改变链接方式**: 将 PRIVATE 改为 PUBLIC，观察效果

## ✅ 常见问题

### Q: 静态库没有生成？
A: 检查 `add_library()` 是否正确设置了 `STATIC`

### Q: 链接错误 "cannot find -llogger"？
A: 检查 `target_link_libraries()` 的库名称是否正确

### Q: 头文件找不到？
A: 确保正确设置了 `target_include_directories()`

## ➡️ 下一步

继续学习 [2.3 动态库](./2.3-shared-library/README.md)，了解动态库的创建和使用。
