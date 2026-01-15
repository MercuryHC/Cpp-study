# STL篇 5.1 - 智能指针

## 📖 本节内容

学习 C++ STL 中的智能指针，包括 `std::unique_ptr`、`std::shared_ptr` 和 `std::weak_ptr`。

## 🎯 学习目标

- 掌握 `std::unique_ptr` 的独占所有权语义
- 掌握 `std::shared_ptr` 的共享所有权语义
- 理解 `std::weak_ptr` 的弱引用作用
- 学会使用自定义删除器
- 了解智能指针在容器中的使用

## 📂 文件结构

```
5.1-smart-pointers/
├── CMakeLists.txt       # CMake配置
└── smart_pointers.cpp   # 演示程序
```

## 🔍 智能指针概述

| 智能指针 | 所有权 | 引用计数 | 适用场景 |
|---------|-------|---------|---------|
| `unique_ptr` | 独占 | 无 | 唯一所有权 |
| `shared_ptr` | 共享 | 有 | 共享所有权 |
| `weak_ptr` | 无 | 无 | 观察共享资源 |

### std::unique_ptr

```cpp
// 创建
auto ptr = std::make_unique<MyClass>();

// 使用
ptr->doSomething();

// 获取原始指针
MyClass* raw = ptr.get();

// 释放
ptr.reset();

// 转移所有权
auto other = std::move(ptr);
```

### std::shared_ptr

```cpp
// 创建
auto ptr = std::make_shared<MyClass>();

// 复制（引用计数增加）
auto copy = ptr;

// 检查引用计数
ptr.use_count();

// 检查是否有效
if (ptr) { /* valid */ }

// 释放
ptr.reset();
```

### std::weak_ptr

```cpp
// 从 shared_ptr 创建
std::weak_ptr<MyClass> weak = shared_ptr;

// 检查有效性
if (auto locked = weak.lock()) {
    // locked 是有效的 shared_ptr
    locked->doSomething();
}

// 检查是否过期
if (weak.expired()) {
    // 资源已被释放
}
```

## 💻 构建与运行

```bash
cd 05-stl-examples/5.1-smart-pointers
mkdir build && cd build
cmake ..
cmake --build .
./smart_pointers
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(SmartPointersDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(smart_pointers smart_pointers.cpp)
```

## ➡️ 下一步

继续学习 [5.2 多线程编程](./5.2-threading/README.md)
