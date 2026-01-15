# CMakeLists.txt - tests 子目录
# 单元测试配置

# ========== 创建测试可执行文件 ==========
add_executable(test_core test_core.cpp)

# 链接到项目库
target_link_libraries(test_core PRIVATE intermediate_lib)

# ========== 注册测试 ==========
add_test(NAME CoreTest COMMAND test_core)

# ========== 使用 CTest 验证 ==========
# 可以使用 ctest 命令运行测试
# ctest --verbose  # 查看详细输出
# ctest --rerun-failed  # 重新运行失败的测试

message(STATUS "  测试已注册: CoreTest")
