/**
 * @file find_package_demo.cpp
 * @brief 外部库查找演示程序
 * 
 * 演示如何使用CMake查找和使用外部库：
 * - 查找 OpenSSL 库
 * - 查找 Threads 库
 * - 使用 Find 模块
 */

#include <iostream>
#include <string>

// 如果找到了 OpenSSL，定义这个宏
#ifdef HAVE_OPENSSL
#include <openssl/md5.h>
#include <openssl/sha.h>
#endif

// 线程支持
#ifdef HAVE_THREADS
#include <thread>
#include <chrono>
#endif

// 计算 MD5 哈希
std::string computeMD5(const std::string& input) {
#ifdef HAVE_OPENSSL
    unsigned char hash[MD5_DIGEST_LENGTH];
    MD5(reinterpret_cast<const unsigned char*>(input.c_str()), 
        input.length(), hash);
    
    std::string result;
    for (int i = 0; i < MD5_DIGEST_LENGTH; ++i) {
        char hex[3];
        snprintf(hex, sizeof(hex), "%02x", hash[i]);
        result += hex;
    }
    return result;
#else
    return "OpenSSL 未找到，使用模拟实现";
#endif
}

// 计算 SHA256 哈希
std::string computeSHA256(const std::string& input) {
#ifdef HAVE_OPENSSL
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()), 
           input.length(), hash);
    
    std::string result;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        char hex[3];
        snprintf(hex, sizeof(hex), "%02x", hash[i]);
        result += hex;
    }
    return result;
#else
    return "OpenSSL 未找到，使用模拟实现";
#endif
}

void printSystemInfo() {
    std::cout << "========================================" << std::endl;
    std::cout << "    外部库查找演示 - 系统信息    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│           系统配置信息             │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    std::cout << "│ 操作系统: " << CMAKE_SYSTEM_NAME << std::endl;
    std::cout << "│ 编译器: " << CMAKE_CXX_COMPILER_ID << std::endl;
    std::cout << "│ 构建类型: " << CMAKE_BUILD_TYPE << std::endl;
    std::cout << "└─────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;
}

void printLibraryStatus() {
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│           库查找状态               │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    
#ifdef HAVE_OPENSSL
    std::cout << "│ OpenSSL: ✓ 已找到" << std::endl;
    std::cout << "│   版本: " << OPENSSL_VERSION_TEXT << std::endl;
#else
    std::cout << "│ OpenSSL: ✗ 未找到" << std::endl;
#endif
    
#ifdef HAVE_THREADS
    std::cout << "│ Threads: ✓ 已找到" << std::endl;
#else
    std::cout << "│ Threads: ✗ 未找到" << std::endl;
#endif
    
    std::cout << "└─────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;
}

#ifdef HAVE_THREADS
void threadDemo() {
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│           线程功能演示             │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    
    std::cout << "│ 启动线程..." << std::endl;
    
    std::thread worker([]() {
        for (int i = 0; i < 5; ++i) {
            std::cout << "│   工作线程: " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        std::cout << "│   工作线程完成" << std::endl;
    });
    
    for (int i = 0; i < 3; ++i) {
        std::cout << "│   主线程: " << i << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    
    worker.join();
    
    std::cout << "└─────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;
}
#endif

int main() {
    printSystemInfo();
    printLibraryStatus();
    
    // 哈希计算演示
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│           哈希计算演示             │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    
    std::string test_input = "CMake-CPP-Mastery-Path";
    std::cout << "│ 输入: \"" << test_input << "\"" << std::endl;
    
    std::cout << "│ MD5: " << computeMD5(test_input) << std::endl;
    std::cout << "│ SHA256: " << computeSHA256(test_input) << std::endl;
    
    std::cout << "└─────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;
    
#ifdef HAVE_THREADS
    threadDemo();
#else
    std::cout << "线程功能不可用" << std::endl;
#endif
    
    std::cout << "✅ 外部库查找演示完成！" << std::endl;
    
    return 0;
}
