# CMakeLists.txt - 基础篇 1.2 CMake核心概念
# 演示CMake中的核心变量和概念

cmake_minimum_required(VERSION 3.16)
project(ConceptsDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 项目版本设置 ==========
# 设置项目版本号，格式为：主版本.次版本.补丁版本
set(PROJECT_VERSION_MAJOR 1)
set(PROJECT_VERSION_MINOR 0)
set(PROJECT_VERSION_PATCH 0)
set(PROJECT_VERSION "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}")

# ========== 可选：定义编译选项 ==========
# option(<option_name> "<description>" <default_value>)
# 创建一个布尔类型的缓存变量，可在CMake GUI中修改
option(ENABLE_DEBUG "启用调试模式" OFF)

# 根据选项设置预处理器定义
if(ENABLE_DEBUG)
    add_compile_definitions(ENABLE_DEBUG)
    message(STATUS "调试模式: 启用")
else()
    message(STATUS "调试模式: 禁用")
endif()

# ========== 创建可执行文件 ==========
add_executable(concepts_demo concepts_demo.cpp)

# ========== 目标属性设置 ==========
# 为目标添加预处理器定义
target_compile_definitions(concepts_demo PRIVATE
    PROJECT_VERSION="${PROJECT_VERSION}"
)

# ========== 打印详细配置信息 ==========
message(STATUS "")
message(STATUS "==============================================")
message(STATUS "ConceptsDemo 项目配置详情")
message(STATUS "==============================================")
message(STATUS "")
message(STATUS "【项目信息】")
message(STATUS "  项目名称: ${PROJECT_NAME}")
message(STATUS "  版本: ${PROJECT_VERSION}")
message(STATUS "  二进制目录: ${CMAKE_BINARY_DIR}")
message(STATUS "  源码目录: ${CMAKE_SOURCE_DIR}")
message(STATUS "")
message(STATUS "【编译器信息】")
message(STATUS "  编译器: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  版本: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  标准: C++${CMAKE_CXX_STANDARD}")
message(STATUS "")
message(STATUS "【构建配置】")
message(STATUS "  构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "  调试模式: ${ENABLE_DEBUG}")
message(STATUS "==============================================")
message(STATUS "")
