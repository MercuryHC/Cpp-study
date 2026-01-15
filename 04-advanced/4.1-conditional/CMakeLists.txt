# CMakeLists.txt - 高级篇 4.1 条件编译
# 演示CMake条件编译的各种场景

cmake_minimum_required(VERSION 3.16)
project(ConditionalDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 1. 构建类型条件 ==========
message(STATUS "")
message(STATUS "========== 构建类型配置 ==========")

# 获取当前构建类型
string(TOLOWER "${CMAKE_BUILD_TYPE}" CMAKE_BUILD_TYPE_LOWER)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "构建类型: Debug")
    # Debug模式下添加额外编译选项
    add_compile_definitions(ENABLE_DEBUG_LOGGING)
else()
    message(STATUS "构建类型: Release")
endif()

# ========== 2. 平台条件 ==========
message(STATUS "")
message(STATUS "========== 平台配置 ==========")

if(WIN32)
    message(STATUS "目标平台: Windows")
    add_compile_definitions(PLATFORM_WINDOWS)
elseif(UNIX AND NOT APPLE)
    message(STATUS "目标平台: Linux")
    add_compile_definitions(PLATFORM_LINUX)
elseif(APPLE)
    message(STATUS "目标平台: macOS")
    add_compile_definitions(PLATFORM_MACOS)
endif()

# ========== 3. 编译器条件 ==========
message(STATUS "")
message(STATUS "========== 编译器配置 ==========")

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(STATUS "编译器: GCC")
    # GCC特定选项
    add_compile_options(-Wall -Wextra)
    add_compile_definitions(COMPILER_GCC)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    message(STATUS "编译器: Clang")
    # Clang特定选项
    add_compile_options(-Wall -Wextra)
    add_compile_definitions(COMPILER_CLANG)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    message(STATUS "编译器: MSVC")
    # MSVC特定选项
    add_compile_options(/W4)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_compile_definitions(COMPILER_MSVC)
endif()

# ========== 4. 功能选项 ==========
message(STATUS "")
message(STATUS "========== 功能选项配置 ==========")

# 可配置选项
option(ENABLE_FEATURE_X "启用功能X" ON)
option(ENABLE_FEATURE_Y "启用功能Y" OFF)

if(ENABLE_FEATURE_X)
    message(STATUS "功能X: 启用")
    add_compile_definitions(ENABLE_FEATURE_X)
else()
    message(STATUS "功能X: 禁用")
endif()

if(ENABLE_FEATURE_Y)
    message(STATUS "功能Y: 启用")
    add_compile_definitions(ENABLE_FEATURE_Y)
else()
    message(STATUS "功能Y: 禁用")
endif()

# ========== 5. 创建可执行文件 ==========
add_executable(conditional_demo conditional_demo.cpp)

# ========== 6. 打印最终配置 ==========
message(STATUS "")
message(STATUS "==============================================")
message(STATUS "最终配置汇总")
message(STATUS "==============================================")
message(STATUS "项目名称: ${PROJECT_NAME}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "编译器: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "平台: ${CMAKE_SYSTEM_NAME}")
message(STATUS "功能X: ${ENABLE_FEATURE_X}")
message(STATUS "功能Y: ${ENABLE_FEATURE_Y}")
message(STATUS "==============================================")
message(STATUS "")
