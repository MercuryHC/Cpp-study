# 基础篇 1.2 - CMake 核心概念

## 📖 本节内容

深入理解 CMake 的核心概念，包括内置变量、构建类型、预处理器定义等。

## 🎯 学习目标

- 理解 CMake 内置变量的含义和用途
- 掌握 `set()` 指令设置变量
- 学会使用 `option()` 创建可配置选项
- 了解预处理器定义的条件编译

## 📂 文件结构

```
.
├── CMakeLists.txt        # CMake配置文件
└── concepts_demo.cpp     # C++源代码
```

## 🔍 CMake 核心概念详解

### 1. 内置变量

CMake 在解析 `project()` 指令时会自动设置很多有用的变量：

```cmake
# 项目级变量
${PROJECT_NAME}           # 项目名称
${PROJECT_SOURCE_DIR}     # 项目源码根目录
${PROJECT_BINARY_DIR}     # 项目构建根目录
${PROJECT_VERSION}        # 项目版本号

# 编译器变量
${CMAKE_CXX_COMPILER_ID}      # 编译器标识（如 GCC, Clang, MSVC）
${CMAKE_CXX_COMPILER_VERSION} # 编译器版本
${CMAKE_CXX_COMPILER}         # 编译器完整路径

# 目录变量
${CMAKE_SOURCE_DIR}       # 最顶层源码目录
${CMAKE_BINARY_DIR}       # 最顶层构建目录
${CMAKE_CURRENT_SOURCE_DIR}  # 当前处理的源码目录
${CMAKE_CURRENT_BINARY_DIR}  # 当前处理的构建目录

# 构建配置变量
${CMAKE_BUILD_TYPE}       # 构建类型（Debug/Release等）
${CMAKE_CXX_STANDARD}     # C++标准版本
```

### 2. 自定义变量

使用 `set()` 指令定义变量：

```cmake
# 定义普通变量
set(VAR_NAME "value")

# 定义列表变量
set(SOURCES main.cpp utils.cpp math.cpp)

# 引用变量
message(STATUS "Value: ${VAR_NAME}")
message(STATUS "Sources: ${SOURCES}")
```

### 3. 选项配置

```cmake
option(ENABLE_FEATURE "描述文字" 默认值)
```

选项特点：
- 创建布尔类型的缓存变量
- 可以在命令行覆盖：`cmake .. -DENABLE_FEATURE=ON`
- 可以在 CMake GUI 中修改
- 缓存后不会因 CMakeLists.txt 改变而改变

### 4. 预处理器定义

```cmake
# 方法1：编译时定义
add_compile_definitions(ENABLE_DEBUG)

# 方法2：目标级定义（推荐）
target_compile_definitions(my_target PRIVATE
    ENABLE_DEBUG=1
    PROJECT_NAME="${PROJECT_NAME}"
)
```

在 C++ 代码中使用：

```cpp
#ifdef ENABLE_DEBUG
    // 调试代码
#endif
```

## 💻 构建与运行

### 基础构建

```bash
mkdir build && cd build
cmake ..
cmake --build .
./concepts_demo
```

### 启用调试模式

```bash
cmake .. -DENABLE_DEBUG=ON
cmake --build .
./concepts_demo
```

## 📊 CMake 工作流程图

```mermaid
graph TD
    A[编写 CMakeLists.txt] --> B[cmake 命令配置]
    B --> C{检测环境}
    C -->|找到CMakeLists.txt| D[Configure阶段]
    C -->|未找到| E[报错]
    D --> F[生成构建系统文件]
    F --> G[cmake --build 编译]
    G --> H[生成可执行文件/库]
    
    style A fill:#e3f2fd,stroke:#1976d2
    style H fill:#c8e6c9,stroke:#388e3c
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(ConceptsDemo LANGUAGES CXX)

# C++标准配置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 版本设置
set(PROJECT_VERSION "1.0.0")

# 可配置选项
option(ENABLE_DEBUG "启用调试模式" OFF)

# 条件编译
if(ENABLE_DEBUG)
    add_compile_definitions(ENABLE_DEBUG)
endif()

# 创建可执行文件
add_executable(concepts_demo concepts_demo.cpp)

# 目标级预处理器定义
target_compile_definitions(concepts_demo PRIVATE
    PROJECT_VERSION="${PROJECT_VERSION}"
)

# 打印配置信息
message(STATUS "项目名称: ${PROJECT_NAME}")
message(STATUS "版本: ${PROJECT_VERSION}")
```

## 🎓 练习题

1. **修改版本号**: 将版本号改为 "2.1.0"
2. **添加新选项**: 创建一个控制日志输出的选项
3. **路径探索**: 打印 `${CMAKE_CURRENT_SOURCE_DIR}` 和 `${CMAKE_CURRENT_BINARY_DIR}`

## ✅ 常见问题

### Q: 变量引用时使用 `${VAR}` 还是 `VAR`？
A: 引用变量时必须使用 `${VAR}` 格式

### Q: 列表变量如何遍历？
A: 使用 `foreach()` 或列表操作函数

### Q: 选项值被缓存了，如何重新设置？
A: 删除 CMakeCache.txt 或使用 `-D<option>=<value>` 覆盖

## ➡️ 下一步

完成基础篇后，进入 [02-初级篇](../02-beginner/2.1-multiple-sources/README.md) 学习多文件项目管理。
