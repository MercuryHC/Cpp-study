# 中级篇 03-intermediate - 多目录结构与测试

## 📖 本节内容

学习 CMake 中级特性，包括多目录结构组织、自定义命令和 CTest 测试集成。

## 🎯 学习目标

- 掌握 `add_subdirectory()` 管理多目录项目
- 学会使用 `configure_file()` 生成配置头文件
- 掌握 `add_custom_command()` 创建自定义构建步骤
- 集成 CTest 进行单元测试

## 📂 文件结构

```
03-intermediate/
├── CMakeLists.txt              # 根CMake配置
├── include/                    # 公共头文件目录
│   └── my_project/
│       └── core.h
├── src/                        # 源代码目录
│   ├── CMakeLists.txt          # src子目录配置
│   ├── main.cpp                # 主程序入口
│   ├── core.cpp                # 核心功能实现
│   └── version.h.in            # 版本头文件模板
├── tests/                      # 测试目录
│   ├── CMakeLists.txt          # 测试配置
│   └── test_core.cpp           # 单元测试
└── scripts/                    # 构建脚本
    └── build.sh
```

## 🔍 核心概念详解

### 1. 多目录结构管理

使用 `add_subdirectory()` 将子目录添加到项目中：

```cmake
# 根 CMakeLists.txt
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/tests)
```

优点：
- 模块化配置
- 便于团队协作
- 支持并行开发

### 2. 配置头文件生成

使用 `configure_file()` 从模板生成实际文件：

```cmake
# version.h.in 模板文件
#define PROJECT_NAME "@PROJECT_NAME@"
#define PROJECT_VERSION "@PROJECT_VERSION@"
```

```cmake
# CMakeLists.txt
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/version.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/version.h
    @ONLY
)
```

`@ONLY` 表示只替换 `@VAR@` 格式的变量。

### 3. 自定义命令

```cmake
add_custom_command(
    OUTPUT build_info.h
    COMMAND ${CMAKE_COMMAND} -E echo "..." > build_info.h
    DEPENDS version.h.in
    COMMENT "生成构建信息"
)
```

参数说明：
- `OUTPUT`: 命令产生的输出文件
- `COMMAND`: 要执行的命令
- `DEPENDS`: 依赖的文件
- `COMMENT`: 构建时的提示信息

### 4. CTest 集成

```cmake
enable_testing()  # 启用测试支持

add_test(NAME TestName COMMAND executable)
```

运行测试：
```bash
ctest              # 运行所有测试
ctest --verbose    # 查看详细输出
ctest -R Core      # 运行名称匹配的测试
```

## 💻 构建与运行

### 基础构建

```bash
cd 03-intermediate
mkdir build && cd build
cmake ..
cmake --build .
ctest
./intermediate_demo
```

### 使用一键构建脚本

```bash
cd 03-intermediate/scripts
chmod +x build.sh
./build.sh
cd ../build
ctest
./intermediate_demo
```

### 输出示例

```
========================================
    中级篇 - 多目录结构项目演示    
========================================

📦 项目信息:
  项目名称: IntermediateDemo
  版本: 1.0.0
  构建时间: 2025-01-15 14:30:25

🔄 数据处理:
  原始数据: 64 34 25 12 22 11 90 45 67 89 33 56 78 21 43 
  处理进度: 100%
  处理结果: 11 12 21 22 25 33 34 43 45 56 64 67 78 89 90 

✅ 多目录结构项目演示完成！
```

## 📊 项目依赖关系

```mermaid
graph TD
    subgraph "src/"
        A[main.cpp] --> B[intermediate_lib]
        C[core.cpp] --> B
        B --> D[intermediate_demo]
    end
    
    subgraph "tests/"
        E[test_core.cpp] --> F[test_core]
        F -->|CTest| G[测试套件]
    end
    
    H[version.h.in] -->|configure_file| I[version.h]
    
    style B fill:#c8e6c9,stroke:#388e3c
    style D fill:#e3f2fd,stroke:#1976d2
    style G fill:#fff3e0,stroke:#e65100
```

## 📝 完整 CMakeLists.txt

### 根目录 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(IntermediateDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/tests)
```

### src/CMakeLists.txt

```cmake
# 版本头文件生成
configure_file(version.h.in ${CMAKE_CURRENT_BINARY_DIR}/version.h @ONLY)

# 自定义命令
add_custom_command(
    OUTPUT build_info.h
    COMMAND ${CMAKE_COMMAND} -E echo "..."
    DEPENDS version.h.in
)

# 创建库
add_library(intermediate_lib core.cpp core.h)
target_include_directories(intermediate_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
    ${CMAKE_CURRENT_BINARY_DIR}
)

# 创建可执行文件
add_executable(intermediate_demo main.cpp)
target_link_libraries(intermediate_demo PRIVATE intermediate_lib)

# 注册测试
add_test(NAME IntermediateDemo COMMAND intermediate_demo)
```

## 🎓 练习题

1. **添加新模块**: 创建新的子目录并添加到项目中
2. **增强测试**: 添加更多的单元测试用例
3. **自定义命令**: 使用自定义命令生成代码文档

## ✅ 常见问题

### Q: 子目录的 CMakeLists.txt 没有被处理？
A: 确保使用了正确的路径，并调用了 `add_subdirectory()`

### Q: 配置文件没有正确替换变量？
A: 检查模板文件中的变量格式是否为 `@VAR@`

### Q: 测试失败但不知道原因？
A: 使用 `ctest --verbose` 查看详细输出

## ➡️ 下一步

完成中级篇后，进入 [04-高级篇](../04-advanced/4.1-conditional/README.md) 学习条件编译和外部库集成。
