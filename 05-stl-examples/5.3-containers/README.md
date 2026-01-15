# STL篇 5.3 - 常用容器

## 📖 本节内容

学习 C++ STL 中常用容器的使用方法，包括顺序容器、关联容器和 C++17 新特性。

## 🎯 学习目标

- 掌握 `std::vector`、`std::list` 顺序容器
- 掌握 `std::map`、`std::unordered_map` 映射容器
- 掌握 `std::set`、`std::unordered_set` 集合容器
- 理解 C++17 的 `std::optional` 和 `std::variant`
- 了解容器适配器的使用

## 📂 文件结构

```
5.3-containers/
├── CMakeLists.txt    # CMake配置
└── containers.cpp    # 演示程序
```

## 🔍 容器分类

### 顺序容器

| 容器 | 特点 | 随机访问 | 插入/删除 |
|-----|------|---------|----------|
| `vector` | 动态数组 | O(1) | 尾部O(1) |
| `deque` | 双端队列 | O(1) | 两端O(1) |
| `list` | 双向链表 | O(n) | O(1) |
| `array` | 固定数组 | O(1) | 不支持 |

### 关联容器

| 容器 | 键有序 | 查找复杂度 |
|-----|-------|----------|
| `map` | 是 | O(log n) |
| `set` | 是 | O(log n) |
| `unordered_map` | 否 | O(1) 平均 |
| `unordered_set` | 否 | O(1) 平均 |

### 容器适配器

| 适配器 | 特点 |
|-------|------|
| `stack` | LIFO |
| `queue` | FIFO |
| `priority_queue` | 最大/最小堆 |

## 💻 构建与运行

```bash
cd 05-stl-examples/5.3-containers
mkdir build && cd build
cmake ..
cmake --build .
./containers
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(ContainersDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(containers containers.cpp)
```

## ✅ 恭喜完成整个教程！

你现在已经掌握了：
- CMake 基础到高级的使用
- 多文件项目管理
- 库的使用和创建
- 测试集成
- 条件编译和外部库
- C++ STL 常用组件

## 🎓 进阶建议

1. 学习 CMake 模块开发
2. 探索包管理器（conan, vcpkg）
3. 学习现代 C++ 最佳实践
4. 了解跨平台开发技巧
