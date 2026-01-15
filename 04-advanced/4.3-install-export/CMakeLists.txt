# CMakeLists.txt - 高级篇 4.3 安装与导出
# 演示如何安装和导出库供其他项目使用

cmake_minimum_required(VERSION 3.16)
project(InstallExportDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 1. 设置安装路径 ==========
# 默认安装到系统目录
# 可以通过 CMAKE_INSTALL_PREFIX 覆盖
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    message(STATUS "使用默认安装路径: ${CMAKE_INSTALL_PREFIX}")
endif()

# ========== 2. 创建库目标 ==========
add_library(my_library STATIC
    my_library.cpp
    my_library.h
)

# 设置库的版本
set_target_properties(my_library PROPERTIES
    VERSION "1.0.0"
    SOVERSION "1"
)

# 导出库（使其他项目可以使用 find_package 找到）
# export(TARGETS <targets> FILE <file>)
export(TARGETS my_library FILE my_library_export.cmake)

# ========== 3. 创建可执行文件 ==========
add_executable(install_export_demo install_export_demo.cpp)
target_link_libraries(install_export_demo PRIVATE my_library)

# ========== 4. 安装配置 ==========
# 安装头文件
install(FILES my_library.h DESTINATION include)

# 安装库文件
install(TARGETS my_library
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

# 安装可执行文件
install(TARGETS install_export_demo
    RUNTIME DESTINATION bin
)

# 安装导出配置
install(FILES my_library_export.cmake DESTINATION cmake)

# 安装配置模板
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/my_library-config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/my_library-config.cmake
    @ONLY
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/my_library-config.cmake DESTINATION cmake)

# ========== 5. 打印安装信息 ==========
message(STATUS "")
message(STATUS "==============================================")
message(STATUS "安装配置完成")
message(STATUS "==============================================")
message(STATUS "安装目标:")
message(STATUS "  - 头文件: \${CMAKE_INSTALL_PREFIX}/include/my_library.h")
message(STATUS "  - 库文件: \${CMAKE_INSTALL_PREFIX}/lib/libmy_library.a")
message(STATUS "  - 可执行: \${CMAKE_INSTALL_PREFIX}/bin/install_export_demo")
message(STATUS "  - CMake配置: \${CMAKE_INSTALL_PREFIX}/cmake/my_library-config.cmake")
message(STATUS "==============================================")
message(STATUS "")
message(STATUS "安装命令: cmake --install <build_dir> [--prefix /path]")
message(STATUS "")
