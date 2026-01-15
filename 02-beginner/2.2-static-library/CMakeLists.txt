# CMakeLists.txt - 初级篇 2.2 静态库创建与使用
# 演示如何创建静态库并链接到可执行文件

cmake_minimum_required(VERSION 3.16)
project(StaticLibraryDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 第一步：创建静态库 ==========
# add_library(<name> STATIC <source files>...)
# - <name>: 库的名称（不是文件名）
# - STATIC: 指定创建静态库
# 静态库文件扩展名：
#   - Linux/macOS: .a
#   - Windows: .lib
add_library(logger STATIC
    ${CMAKE_SOURCE_DIR}/lib/logger.cpp
    ${CMAKE_SOURCE_DIR}/lib/logger.h
)

# 设置库的输出目录（可选）
set_target_properties(logger PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib
)

# 为库目标添加包含目录
target_include_directories(logger PUBLIC
    ${CMAKE_SOURCE_DIR}/lib
)

# ========== 第二步：创建可执行文件并链接静态库 ==========
add_executable(static_demo ${CMAKE_SOURCE_DIR}/src/main.cpp)

# target_link_libraries(<target> <item>...)
# 将库链接到可执行文件
target_link_libraries(static_demo PRIVATE logger)

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "静态库项目配置")
message(STATUS "=======================")
message(STATUS "库类型: 静态库 (STATIC)")
message(STATUS "库名称: logger")
message(STATUS "可执行文件: static_demo")
message(STATUS "链接方式: PRIVATE")
message(STATUS "=======================")
message(STATUS "")
