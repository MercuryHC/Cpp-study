# CMakeLists.txt - 初级篇 2.1 多源文件编译
# 演示如何编译包含多个源文件的CMake项目

cmake_minimum_required(VERSION 3.16)
project(MultiSourceDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 方法1：显式列出所有源文件 ==========
# 适用于源文件较少且固定的情况
set(SOURCES
    main.cpp
    math_utils.cpp
    math_utils.h
)

# ========== 方法2：使用 file(GLOB) 自动收集源文件 ==========
# 适用于源文件经常增删的情况
# 注意：GLOB 可能会在文件变化时需要重新运行 cmake
# file(GLOB SOURCES "${CMAKE_SOURCE_DIR}/*.cpp")

# ========== 创建可执行文件 ==========
add_executable(multi_source_demo ${SOURCES})

# ========== 包含目录配置 ==========
# 因为头文件和源文件在同一目录，所以不需要额外配置
# 如果头文件在单独目录，需要使用 target_include_directories()
# target_include_directories(multi_source_demo PRIVATE ${CMAKE_SOURCE_DIR})

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "多源文件项目配置")
message(STATUS "=======================")
message(STATUS "源文件数量: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "源文件列表:")
foreach(file ${SOURCES})
    message(STATUS "  - ${file}")
endforeach()
message(STATUS "=======================")
message(STATUS "")
