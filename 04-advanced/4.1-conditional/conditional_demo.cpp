/**
 * @file conditional_demo.cpp
 * @brief 条件编译演示程序
 * 
 * 演示CMake条件编译的各种场景：
 * - 平台检测（Windows/Linux/macOS）
 * - 编译器检测（GCC/Clang/MSVC）
 * - 构建类型检测（Debug/Release）
 * - 自定义选项检测
 */

#include <iostream>
#include <string>
#include <vector>

// 平台检测宏
#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
    #define PLATFORM_WINDOWS 1
    #define PLATFORM_NAME "Windows"
#elif defined(__linux__)
    #define PLATFORM_LINUX 1
    #define PLATFORM_NAME "Linux"
#elif defined(__APPLE__) && defined(__MACH__)
    #define PLATFORM_MACOS 1
    #define PLATFORM_NAME "macOS"
#else
    #define PLATFORM_UNKNOWN 1
    #define PLATFORM_NAME "Unknown"
#endif

// 编译器检测宏
#if defined(__GNUC__)
    #define COMPILER_GCC 1
    #define COMPILER_NAME "GCC " __VERSION__
#elif defined(__clang__)
    #define COMPILER_CLANG 1
    #define COMPILER_NAME "Clang " __clang_version__
#elif defined(_MSC_VER)
    #define COMPILER_MSVC 1
    #define COMPILER_NAME "MSVC " _MSC_VER
#else
    #define COMPILER_UNKNOWN 1
    #define COMPILER_NAME "Unknown"
#endif

// 构建类型检测
#ifdef NDEBUG
    #define BUILD_TYPE "Release"
#else
    #define BUILD_TYPE "Debug"
#endif

// 功能开关检测（由CMake传递）
#ifdef ENABLE_FEATURE_X
    #define HAS_FEATURE_X 1
#else
    #define HAS_FEATURE_X 0
#endif

#ifdef ENABLE_FEATURE_Y
    #define HAS_FEATURE_Y 1
#else
    #define HAS_FEATURE_Y 0
#endif

// 打印平台信息
void printPlatformInfo() {
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         平台信息检测结果           │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    std::cout << "│ 操作系统: " << PLATFORM_NAME << std::endl;
    
#ifdef PLATFORM_WINDOWS
    std::cout << "│   ✓ 检测到 Windows 平台" << std::endl;
#elif defined(PLATFORM_LINUX)
    std::cout << "│   ✓ 检测到 Linux 平台" << std::endl;
#elif defined(PLATFORM_MACOS)
    std::cout << "│   ✓ 检测到 macOS 平台" << std::endl;
#else
    std::cout << "│   ? 未知平台" << std::endl;
#endif
    std::cout << "└─────────────────────────────────────┘" << std::endl;
}

// 打印编译器信息
void printCompilerInfo() {
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         编译器信息检测结果          │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    std::cout << "│ 编译器: " << COMPILER_NAME << std::endl;
    
#ifdef COMPILER_GCC
    std::cout << "│   ✓ GCC 特定功能可用" << std::endl;
#elif defined(COMPILER_CLANG)
    std::cout << "│   ✓ Clang 特定功能可用" << std::endl;
#elif defined(COMPILER_MSVC)
    std::cout << "│   ✓ MSVC 特定功能可用" << std::endl;
#endif
    std::cout << "└─────────────────────────────────────┘" << std::endl;
}

// 打印构建类型信息
void printBuildTypeInfo() {
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         构建类型检测结果            │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    std::cout << "│ 构建类型: " << BUILD_TYPE << std::endl;
    
#ifdef NDEBUG
    std::cout << "│   ✓ 发布优化模式" << std::endl;
#else
    std::cout << "│   ✓ 调试模式（包含调试信息）" << std::endl;
#endif
    std::cout << "└─────────────────────────────────────┘" << std::endl;
}

// 平台特定实现：Windows
#ifdef PLATFORM_WINDOWS
void platformSpecificFunction() {
    std::cout << "│   [Windows API 调用]" << std::endl;
    std::cout << "│   使用 Windows 特定的实现方式" << std::endl;
}
#endif

// 平台特定实现：Linux
#ifdef PLATFORM_LINUX
void platformSpecificFunction() {
    std::cout << "│   [Linux API 调用]" << std::endl;
    std::cout << "│   使用 Linux 特定的实现方式" << std::endl;
}
#endif

// 平台特定实现：macOS
#ifdef PLATFORM_MACOS
void platformSpecificFunction() {
    std::cout << "│   [macOS API 调用]" << std::endl;
    std::cout << "│   使用 macOS 特定的实现方式" << std::endl;
}
#endif

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    高级篇 - 条件编译演示    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // 打印各类信息
    printPlatformInfo();
    std::cout << std::endl;
    
    printCompilerInfo();
    std::cout << std::endl;
    
    printBuildTypeInfo();
    std::cout << std::endl;

    // 功能开关测试
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         功能开关检测结果            │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    std::cout << "│ 功能 X: " << (HAS_FEATURE_X ? "启用" : "禁用") << std::endl;
    std::cout << "│ 功能 Y: " << (HAS_FEATURE_Y ? "启用" : "禁用") << std::endl;
    std::cout << "└─────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;

    // 平台特定代码演示
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         平台特定功能演示            │" << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
    platformSpecificFunction();
    std::cout << "└─────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;

    std::cout << "✅ 条件编译演示完成！" << std::endl;

    return 0;
}
