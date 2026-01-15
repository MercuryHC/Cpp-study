# CMakeLists.txt - src 子目录
# 包含主程序和版本生成

# ========== 第一步：配置版本文件 ==========
# 使用 configure_file() 从模板生成版本头文件
# configure_file(<input> <output> [COPYONLY] [ESCAPE_QUOTES])
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/version.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/version.h
    @ONLY
)

# ========== 第二步：创建自定义命令生成构建时间 ==========
# add_custom_command(OUTPUT <output> COMMAND <command>...)
# 创建一个自定义命令来生成版本信息文件

# 生成build_info.txt
add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/build_info.h
    COMMAND ${CMAKE_COMMAND} -E echo "#define BUILD_TIME \"$(date +'%Y-%m-%d %H:%M:%S')\"" > ${CMAKE_CURRENT_BINARY_DIR}/build_info.h
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/version.h.in
    COMMENT "生成构建时间信息"
)

# ========== 第三步：创建库目标 ==========
# 将核心功能编译为库
add_library(intermediate_lib
    ${CMAKE_CURRENT_SOURCE_DIR}/core.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/core.h
)

target_include_directories(intermediate_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
    ${CMAKE_CURRENT_BINARY_DIR}
)

# ========== 第四步：创建可执行文件 ==========
add_executable(intermediate_demo
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

# 链接库
target_link_libraries(intermediate_demo PRIVATE intermediate_lib)

# ========== 添加测试 ==========
# add_test(NAME <name> COMMAND <command>)
# 注册测试用例
add_test(NAME IntermediateDemo COMMAND ${CMAKE_CURRENT_BINARY_DIR}/intermediate_demo)

# ========== 打印信息 ==========
message(STATUS "")
message(STATUS "  源码目录已配置")
message(STATUS "  库目标: intermediate_lib")
message(STATUS "  可执行文件: intermediate_demo")
message(STATUS "  测试命令: ctest")
message(STATUS "")
