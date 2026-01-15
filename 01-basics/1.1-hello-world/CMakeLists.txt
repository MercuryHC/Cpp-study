# CMakeLists.txt - 基础篇 1.1 Hello World
# 这是最简单的CMake项目配置

# 1. 指定CMake最低版本要求
#    CMake版本号遵循语义化版本：主版本.次版本.补丁版本
#    推荐使用3.16+，因为它支持现代CMake的大部分特性
cmake_minimum_required(VERSION 3.16)

# 2. 定义项目名称和语言
#    project(<name> [LANGUAGES <language>...])
#    LANGUAGES 指定项目使用的编程语言，CXX表示C++
#    不指定LANGUAGES时，默认包含C和C++
project(HelloWorld LANGUAGES CXX)

# 3. 设置C++标准
#    方法一：使用CMAKE_CXX_STANDARD（推荐）
#    设置所需的C++标准版本
set(CMAKE_CXX_STANDARD 17)

#    要求必须使用指定的标准
#    设置为ON后，如果编译器不支持该标准会报错
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#    关闭编译器扩展（如GNU扩展）
#    设置为ON会使用编译器特定的扩展
set(CMAKE_CXX_EXTENSIONS OFF)

# 4. 创建可执行文件
#    add_executable(<target> <source files>...)
#    <target> 是目标的名称
#    <source files> 是源文件列表
add_executable(hello_world main.cpp)

# 5. (可选) 打印配置信息
message(STATUS "")
message(STATUS "Hello World 项目配置")
message(STATUS "=======================")
message(STATUS "CMake 版本: ${CMAKE_VERSION}")
message(STATUS "C++ 编译器: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "=======================")
message(STATUS "")
