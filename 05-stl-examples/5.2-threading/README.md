# STL篇 5.2 - 多线程编程

## 📖 本节内容

学习 C++ STL 中的多线程编程支持，包括线程创建、同步原语和异步操作。

## 🎯 学习目标

- 掌握 `std::thread` 创建和管理线程
- 使用 `std::mutex` 保护共享数据
- 使用 `std::condition_variable` 实现线程通信
- 使用 `std::future/std::async` 进行异步编程
- 理解 `std::atomic` 原子操作

## 📂 文件结构

```
5.2-threading/
├── CMakeLists.txt    # CMake配置
└── threading.cpp     # 演示程序
```

## 🔍 多线程组件概述

| 组件 | 用途 |
|-----|------|
| `std::thread` | 创建和管理线程 |
| `std::mutex` | 互斥锁保护共享数据 |
| `std::lock_guard` | RAII 风格的互斥锁 |
| `std::unique_lock` | 灵活的互斥锁管理 |
| `std::condition_variable` | 线程间条件同步 |
| `std::future` | 获取异步操作结果 |
| `std::async` | 简化异步任务启动 |
| `std::atomic` | 原子数据类型 |

### std::thread

```cpp
// 创建线程
std::thread t(function, args...);

// 等待线程完成
t.join();

// 分离线程
t.detach();

// 检查是否可join
if (t.joinable()) { /* ... */ }
```

### std::mutex

```cpp
std::mutex mtx;

// 加锁
mtx.lock();

// 解锁
mtx.unlock();

// RAII 风格（推荐）
std::lock_guard<std::mutex> lock(mtx);
// 自动解锁
```

### std::future

```cpp
// 启动异步任务
auto future = std::async(std::launch::async, function, args);

// 获取结果
auto result = future.get();  // 阻塞等待

// 检查是否就绪
if (future.valid()) { /* ... */ }
```

## 💻 构建与运行

```bash
cd 05-stl-examples/5.2-threading
mkdir build && cd build
cmake ..
cmake --build .
./threading
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(ThreadingDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(threading threading.cpp)

target_link_libraries(threading PRIVATE Threads::Threads)
```

## ➡️ 下一步

继续学习 [5.3 常用容器](./5.3-containers/README.md)
