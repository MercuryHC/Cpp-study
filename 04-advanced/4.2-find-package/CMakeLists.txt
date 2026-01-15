# CMakeLists.txt - 高级篇 4.2 外部库查找
# 演示如何使用 find_package 查找和使用外部库

cmake_minimum_required(VERSION 3.16)
project(FindPackageDemo LANGUAGES CXX)

# ========== C++ 标准配置 ==========
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ========== 1. 查找 Threads 库 ==========
# CMake 3.1+ 内置的 Threads 查找模块
find_package(Threads REQUIRED)

if(Threads_FOUND)
    message(STATUS "Threads 库: 已找到")
    add_compile_definitions(HAVE_THREADS)
else()
    message(WARNING "Threads 库: 未找到")
endif()

# ========== 2. 查找 OpenSSL 库 ==========
# 方式1：使用 CMake 内置的 FindOpenSSL 模块
find_package(OpenSSL REQUIRED)

if(OpenSSL_FOUND)
    message(STATUS "OpenSSL 库: 已找到")
    message(STATUS "  版本: ${OPENSSL_VERSION}")
    message(STATUS "  头文件: ${OPENSSL_INCLUDE_DIR}")
    message(STATUS "  库文件: ${OPENSSL_CRYPTO_LIBRARY}")
    add_compile_definitions(HAVE_OPENSSL)
else()
    message(WARNING "OpenSSL 库: 未找到")
    message(WARNING "  将使用模拟实现")
endif()

# ========== 3. 查找其他常用库（可选） ==========
# 查找 Boost（如果需要）
find_package(Boost 1.70 QUIET)
if(Boost_FOUND)
    message(STATUS "Boost 库: 已找到")
    message(STATUS "  版本: ${Boost_VERSION}")
else()
    message(STATUS "Boost 库: 未找到（可选）")
endif()

# ========== 4. 创建可执行文件 ==========
add_executable(find_package_demo find_package_demo.cpp)

# ========== 5. 链接外部库 ==========
target_link_libraries(find_package_demo PRIVATE
    Threads::Threads
    OpenSSL::Crypto
)

# ========== 6. 打印配置信息 ==========
message(STATUS "")
message(STATUS "==============================================")
message(STATUS "外部库查找配置完成")
message(STATUS "==============================================")
message(STATUS "已找到的库:")
message(STATUS "  - Threads: ${Threads_FOUND}")
message(STATUS "  - OpenSSL: ${OpenSSL_FOUND}")
message(STATUS "==============================================")
message(STATUS "")
