# CMakeLists.txt - 初级篇 2.3 动态库创建与使用
# 演示如何创建动态库（共享库）并链接到可执行文件

cmake_minimum_required(VERSION 3.16)
project(SharedLibraryDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 第一步：创建动态库 ==========
# add_library(<name> SHARED <source files>...)
# - <name>: 库的名称
# - SHARED: 指定创建动态库（共享库）
# 动态库文件扩展名：
#   - Linux: .so
#   - macOS: .dylib
#   - Windows: .dll
add_library(string_utils SHARED
    string_utils.cpp
    string_utils.h
)

# 设置动态库版本
# 格式：主版本.次版本.补丁版本
set_target_properties(string_utils PROPERTIES
    VERSION "1.0.0"      # 完整版本
    SOVERSION "1"        # 接口版本
    OUTPUT_NAME "string_utils"  # 输出文件名
)

# 为库目标添加包含目录
target_include_directories(string_utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# ========== 第二步：创建可执行文件 ==========
add_executable(shared_demo main.cpp)

# 设置可执行文件输出目录
set_target_properties(shared_demo PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接动态库
target_link_libraries(shared_demo PRIVATE string_utils)

# ========== 第三步：设置运行时搜索路径（重要！） ==========
# 在Linux/macOS上，需要设置运行时链接器搜索路径
# 方法1：使用 RPATH
set_target_properties(shared_demo PROPERTIES
    BUILD_RPATH "$ORIGIN"  # 构建时使用相对路径
    INSTALL_RPATH "$ORIGIN"  # 安装时使用相对路径
)

# ========== 打印配置信息 ==========
message(STATUS "")
message(STATUS "动态库项目配置")
message(STATUS "=======================")
message(STATUS "库类型: 动态库 (SHARED)")
message(STATUS "库名称: string_utils")
message(STATUS "库文件: libstring_utils.so / string_utils.dll")
message(STATUS "可执行文件: shared_demo")
message(STATUS "RPATH设置: $ORIGIN")
message(STATUS "=======================")
message(STATUS "")
