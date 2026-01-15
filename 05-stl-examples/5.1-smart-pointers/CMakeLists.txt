# CMakeLists.txt - STL篇 5.1 智能指针
# 演示CMake中C++标准库的智能指针使用

cmake_minimum_required(VERSION 3.16)
project(SmartPointersDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
# 智能指针需要C++11或更高版本
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 可选：启用地址 sanitizer（调试用） ==========
# option(ENABLE_SANITIZER "Enable Address Sanitizer" OFF)
# if(ENABLE_SANITIZER)
#     add_compile_options(-fsanitize=address -g)
#     add_link_options(-fsanitize=address)
# endif()

# ========== 创建可执行文件 ==========
add_executable(smart_pointers smart_pointers.cpp)

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "智能指针演示项目配置")
message(STATUS "==============================================")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "编译选项: -std=c++${CMAKE_CXX_STANDARD}")
message(STATUS "==============================================")
message(STATUS "")
message(STATUS "支持的智能指针:")
message(STATUS "  - std::unique_ptr (C++11)")
message(STATUS "  - std::shared_ptr (C++11)")
message(STATUS "  - std::weak_ptr (C++11)")
message(STATUS "")
