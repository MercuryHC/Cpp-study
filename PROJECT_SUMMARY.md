# CMake C++ 精通之路 - 项目总结

## 项目概述

本项目是一个系统化的 CMake + C++ 学习教程，从入门到精通，循序渐进地讲解 CMake 的使用方法。每个章节都是独立可编译的项目，方便学习者逐个验证和实践。

## 项目结构

```
CMake-CPP-Mastery-Path/
├── CMakeLists.txt              # 根CMake配置
├── README.md                   # 项目主文档
├── 01-basics/                  # 基础篇
│   ├── 1.1-hello-world/        # Hello World项目
│   └── 1.2-concepts/           # CMake核心概念
├── 02-beginner/                # 初级篇
│   ├── 2.1-multiple-sources/   # 多源文件编译
│   ├── 2.2-static-library/     # 静态库使用
│   ├── 2.3-shared-library/     # 动态库使用
│   └── README.md               # 初级篇说明
├── 03-intermediate/            # 中级篇
│   ├── include/                # 头文件目录
│   ├── src/                    # 源代码目录
│   ├── tests/                  # 测试代码
│   └── README.md               # 中级篇说明
├── 04-advanced/                # 高级篇
│   ├── 4.1-conditional/        # 条件编译
│   ├── 4.2-find-package/       # 外部库查找
│   └── 4.3-install-export/     # 安装与导出
├── 05-stl-examples/            # STL库使用篇
│   ├── 5.1-smart-pointers/     # 智能指针
│   ├── 5.2-threading/          # 多线程编程
│   └── 5.3-containers/         # 常用容器
└── docs/                       # 文档资源
    └── visual_assets/          # 可视化图表
```

## 学习路线

```
基础篇 → 初级篇 → 中级篇 → 高级篇 → STL篇
  ↓        ↓        ↓        ↓        ↓
Hello    多文件   多目录   条件编译  智能指针
World    静态库   测试     外部库    多线程
概念     动态库   自定义   安装导出  容器
```

## 各章节内容

### 基础篇（01-basics）

**1.1 Hello World**
- CMake项目基本结构
- `cmake_minimum_required()`、`project()`、`add_executable()` 指令
- C++标准配置
- 构建和运行流程

**1.2 核心概念**
- CMake内置变量（`${CMAKE_SOURCE_DIR}`、`${CMAKE_BUILD_TYPE}` 等）
- 自定义变量设置
- 编译选项配置
- 条件判断

### 初级篇（02-beginner）

**2.1 多源文件编译**
- 源文件管理（显式列表和GLOB方式）
- 头文件和源文件组织
- `target_include_directories()` 使用

**2.2 静态库**
- `add_library(... STATIC)` 创建静态库
- 库链接和包含目录设置
- PUBLIC/PRIVATE/INTERFACE 访问权限

**2.3 动态库**
- `add_library(... SHARED)` 创建动态库
- 版本控制（VERSION、SOVERSION）
- RPATH设置
- 符号导出（Windows）

### 中级篇（03-intermediate）

- 多目录结构组织
- `add_subdirectory()` 子目录管理
- `configure_file()` 配置文件生成
- `add_custom_command()` 自定义命令
- CTest 测试集成
- 构建脚本编写

### 高级篇（04-advanced）

**4.1 条件编译**
- 平台检测（WIN32、UNIX、APPLE）
- 编译器检测（GCC、Clang、MSVC）
- 构建类型判断
- 功能选项配置

**4.2 外部库查找**
- `find_package()` 查找外部库
- Threads 库查找
- OpenSSL 库查找
- 导入目标链接

**4.3 安装与导出**
- `install()` 安装文件
- `export()` 导出库
- Config.cmake 配置模板
- 安装路径配置

### STL篇（05-stl-examples）

**5.1 智能指针**
- `std::unique_ptr` 独占所有权
- `std::shared_ptr` 共享所有权
- `std::weak_ptr` 弱引用
- 自定义删除器

**5.2 多线程**
- `std::thread` 线程创建
- `std::mutex` 互斥锁
- `std::condition_variable` 条件变量
- `std::future`/`std::async` 异步操作
- `std::atomic` 原子操作

**5.3 常用容器**
- `std::vector` 动态数组
- `std::list` 双向链表
- `std::map`/`std::unordered_map` 映射
- `std::set`/`std::unordered_set` 集合
- `std::optional` 可选值（C++17）
- `std::variant` 变体类型（C++17）

## 快速开始

### 环境要求

- CMake 3.16+
- C++ 编译器（GCC 9+ / Clang 10+ / MSVC 2019+）
- Linux / macOS / Windows

### 构建单个章节

```bash
# 进入章节目录
cd 01-basics/1.1-hello-world

# 创建构建目录
mkdir build && cd build

# 配置项目
cmake ..

# 编译
cmake --build .

# 运行
./hello_world  # Linux/macOS
hello_world.exe # Windows
```

### 运行测试

```bash
cd 03-intermediate/build
ctest           # 运行所有测试
ctest --verbose # 查看详细输出
```

## 可视化资源

项目包含以下可视化图表：

1. **CMake构建流程图**：展示从源码到可执行文件的完整构建过程
2. **学习路径图**：展示各章节的递进关系
3. **库类型对比图**：静态库与动态库的比较

## 项目特点

1. **循序渐进**：从最简单的Hello World到复杂的项目结构
2. **独立运行**：每个子目录都是独立可编译的项目
3. **详细文档**：每个章节都有完整的README教程
4. **可视化**：使用Mermaid图表展示构建流程和依赖关系
5. **最佳实践**：采用Modern CMake（Target-based）风格
6. **跨平台**：兼容Linux、macOS、Windows

## 推荐学习顺序

1. 先完成基础篇，理解CMake基本概念
2. 再学习初级篇，掌握文件管理和库的使用
3. 然后进入中级篇，学习项目结构和测试
4. 接着是高级篇，了解条件编译和外部库
5. 最后是STL篇，学习C++标准库的使用

## 文件统计

| 类别 | 数量 |
|-----|------|
| CMakeLists.txt | 15个 |
| C++ 源文件 | 18个 |
| C++ 头文件 | 8个 |
| README文档 | 16个 |
| 总计 | 57个文件 |

## 扩展建议

完成本教程后，可以进一步学习：

1. CMake 模块开发
2. 包管理器（conan、vcpkg）
3. 交叉编译
4. CI/CD 集成
5. 性能优化

## 许可证

本项目采用MIT许可证开源。

---

**祝你学习愉快！🎉**
