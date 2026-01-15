# CMakeLists.txt - STL篇 5.3 常用容器
# 演示CMake中C++标准库的容器使用

cmake_minimum_required(VERSION 3.16)
project(ContainersDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 创建可执行文件 ==========
add_executable(containers containers.cpp)

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "常用容器演示项目配置")
message(STATUS "==============================================")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "==============================================")
message(STATUS "")
message(STATUS "覆盖的容器:")
message(STATUS "  - std::vector (动态数组)")
message(STATUS "  - std::list (双向链表)")
message(STATUS "  - std::map (有序映射)")
message(STATUS "  - std::unordered_map (哈希映射)")
message(STATUS "  - std::set (有序集合)")
message(STATUS "  - std::optional (可选值)")
message(STATUS "  - std::variant (变体类型)")
message(STATUS "  - std::stack/queue (容器适配器)")
message(STATUS "")
