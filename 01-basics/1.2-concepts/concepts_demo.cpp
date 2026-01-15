/**
 * @file concepts_demo.cpp
 * @brief CMake核心概念演示程序
 * 
 * 本程序演示CMake中的一些核心概念：
 * - 预处理指令的使用
 * - 编译器版本检测
 * - 平台相关代码
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// 演示CMake传递的预定义变量
#ifdef PROJECT_VERSION
    const std::string PROJECT_VERSION_STR = "${PROJECT_VERSION}";
#else
    const std::string PROJECT_VERSION_STR = "Unknown";
#endif

// 演示条件编译
#ifdef ENABLE_DEBUG
    #define DEBUG_MODE true
#else
    #define DEBUG_MODE false
#endif

// 演示平台检测
#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
    const std::string PLATFORM = "Windows";
#elif defined(__linux__)
    const std::string PLATFORM = "Linux";
#elif defined(__APPLE__) && defined(__MACH__)
    const std::string PLATFORM = "macOS";
#else
    const std::string PLATFORM = "Unknown";
#endif

// 演示简单的类定义
class CMakeConceptDemo {
private:
    std::string name_;
    int value_;
    
public:
    // 构造函数
    CMakeConceptDemo(const std::string& name, int value) 
        : name_(name), value_(value) {}
    
    // 演示智能指针的使用
    static std::unique_ptr<CMakeConceptDemo> create(const std::string& name, int value) {
        return std::make_unique<CMakeConceptDemo>(name, value);
    }
    
    // 演示vector容器的使用
    void display() const {
        std::cout << "  [" << name_ << "] 值: " << value_ << std::endl;
    }
    
    // 演示访问器方法
    const std::string& getName() const { return name_; }
    int getValue() const { return value_; }
};

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    CMake 核心概念演示    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 1. 项目信息演示
    std::cout << "📦 项目信息:" << std::endl;
    std::cout << "  项目名称: " << PROJECT_NAME << std::endl;
    std::cout << "  项目版本: " << PROJECT_VERSION_STR << std::endl;
    std::cout << std::endl;
    
    // 2. 构建环境演示
    std::cout << "🔧 构建环境:" << std::endl;
    std::cout << "  操作系统: " << PLATFORM << std::endl;
    std::cout << "  编译器: " << CMAKE_CXX_COMPILER_ID << std::endl;
    std::cout << "  C++ 标准: " << CMAKE_CXX_STANDARD << std::endl;
    std::cout << "  构建类型: " << CMAKE_BUILD_TYPE << std::endl;
    std::cout << std::endl;
    
    // 3. 路径变量演示
    std::cout << "📁 目录路径:" << std::endl;
    std::cout << "  源码目录: " << CMAKE_SOURCE_DIR << std::endl;
    std::cout << "  构建目录: " << CMAKE_BINARY_DIR << std::endl;
    std::cout << std::endl;
    
    // 4. 条件编译演示
    std::cout << "⚙️  配置选项:" << std::endl;
    std::cout << "  调试模式: " << (DEBUG_MODE ? "启用" : "禁用") << std::endl;
    std::cout << std::endl;
    
    // 5. STL容器演示
    std::cout << "📚 STL 容器演示:" << std::endl;
    std::vector<std::unique_ptr<CMakeConceptDemo>> demos;
    demos.push_back(CMakeConceptDemo::create("Vector示例", 100));
    demos.push_back(CMakeConceptDemo::create("智能指针", 200));
    demos.push_back(CMakeConceptDemo::create("Lambda表达式", 300));
    
    for (const auto& demo : demos) {
        demo->display();
    }
    std::cout << std::endl;
    
    // 6. 高级特性演示
    std::cout << "🚀 高级特性:" << std::endl;
    auto demo = CMakeConceptDemo::create("Modern C++", 999);
    std::cout << "  使用智能指针创建的对象: ";
    std::cout << demo->getName() << " = " << demo->getValue() << std::endl;
    std::cout << std::endl;
    
    // 自动释放智能指针
    demo.reset();
    
    std::cout << "✅ CMake核心概念演示完成！" << std::endl;
    
    return 0;
}
