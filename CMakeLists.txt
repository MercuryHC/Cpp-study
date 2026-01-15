# CMake-CPP-Mastery-Path 根 CMakeLists.txt
# 用于一次性构建所有教程项目

cmake_minimum_required(VERSION 3.16)
project(CMakeCPPMasteryPath LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置构建类型（如果未指定）
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to 'Release' as none was specified.")
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "RelWithDebInfo" "MinSizeRel")
endif()

# 全局包含目录
# 注意：这里只是声明，实际使用 target_include_directories 更佳

# 打印配置信息
message(STATUS "")
message(STATUS "==============================================")
message(STATUS "CMake C++ 精通之路 - 构建配置")
message(STATUS "==============================================")
message(STATUS "CMake 版本: ${CMAKE_VERSION}")
message(STATUS "C++ 编译器: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "构建目录: ${CMAKE_BINARY_DIR}")
message(STATUS "源码目录: ${CMAKE_SOURCE_DIR}")
message(STATUS "==============================================")
message(STATUS "")

# 可选：包含各个子项目的 CMakeLists.txt
# 如果希望一次性构建所有教程，取消下面的注释
# add_subdirectory(01-basics)
# add_subdirectory(02-beginner)
# add_subdirectory(03-intermediate)
# add_subdirectory(04-advanced)
# add_subdirectory(05-stl-examples)

message(STATUS "提示：每个子目录都是独立可编译的项目")
message(STATUS "请进入相应目录进行构建，例如：")
message(STATUS "  cd 01-basics/1.1-hello-world")
message(STATUS "  mkdir build && cd build")
message(STATUS "  cmake .. && cmake --build .")
message(STATUS "")
