# CMakeLists.txt - STL篇 5.2 多线程编程
# 演示CMake中C++多线程支持

cmake_minimum_required(VERSION 3.16)
project(ThreadingDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 查找 Threads 库 ==========
# CMake 3.1+ 内置 Threads 查找
find_package(Threads REQUIRED)

# ========== 创建可执行文件 ==========
add_executable(threading threading.cpp)

# ========== 链接线程库 ==========
target_link_libraries(threading PRIVATE Threads::Threads)

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "多线程演示项目配置")
message(STATUS "==============================================")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "Threads 库: 已找到")
message(STATUS "==============================================")
message(STATUS "")
message(STATUS "多线程特性:")
message(STATUS "  - std::thread")
message(STATUS "  - std::mutex")
message(STATUS "  - std::condition_variable")
message(STATUS "  - std::future/std::async")
message(STATUS "  - std::atomic")
message(STATUS "")
