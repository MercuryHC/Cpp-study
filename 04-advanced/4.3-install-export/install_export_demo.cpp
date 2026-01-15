/**
 * @file install_export_demo.cpp
 * @brief 安装与导出演示程序
 */

#include <iostream>
#include "my_library.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    高级篇 - 安装与导出演示    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 使用库功能
    auto result = MyLibrary::add(10, 20);
    std::cout << "计算结果: 10 + 20 = " << result << std::endl;
    
    std::cout << std::endl;
    std::cout << "✅ 安装与导出演示完成！" << std::endl;
    
    return 0;
}
