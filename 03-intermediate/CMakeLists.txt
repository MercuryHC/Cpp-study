# CMakeLists.txt - 中级篇 03-intermediate
# 演示多目录结构、自定义命令和CTest集成

cmake_minimum_required(VERSION 3.16)
project(IntermediateDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 启用测试 ==========
enable_testing()

# ========== 添加子目录 ==========
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src)

# 测试子目录（有条件添加）
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/tests)
endif()

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "中级篇 - 多目录结构项目配置")
message(STATUS "==============================================")
message(STATUS "源码目录: ${CMAKE_SOURCE_DIR}")
message(STATUS "包含目录: ${CMAKE_SOURCE_DIR}/include")
message(STATUS "测试已启用: YES")
message(STATUS "==============================================")
message(STATUS "")
