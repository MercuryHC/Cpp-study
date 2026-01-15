/**
 * @file main.cpp
 * @brief 主程序入口 - 演示动态库的使用
 */

#include <iostream>
#include <string>
#include "string_utils.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    动态库使用演示 - 字符串工具    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // 测试字符串转换
    std::cout << "🔤 字符串转换测试:" << std::endl;
    std::string original = "Hello, World!";
    std::cout << "  原文: \"" << original << "\"" << std::endl;
    std::cout << "  大写: \"" << StringUtils::toUpper(original) << "\"" << std::endl;
    std::cout << "  小写: \"" << StringUtils::toLower(original) << "\"" << std::endl;
    std::cout << std::endl;

    // 测试字符串修剪
    std::cout << "✂️ 字符串修剪测试:" << std::endl;
    std::string with_spaces = "   Hello, CMake!   ";
    std::cout << "  原文: \"" << with_spaces << "\"" << std::endl;
    std::cout << "  修剪后: \"" << StringUtils::trim(with_spaces) << "\"" << std::endl;
    std::cout << std::endl;

    // 测试字符串分割
    std::cout << "📐 字符串分割测试:" << std::endl;
    std::string csv = "apple,banana,cherry,date";
    std::cout << "  原文: \"" << csv << "\"" << std::endl;
    auto parts = StringUtils::split(csv, ',');
    std::cout << "  分割结果: ";
    for (const auto& part : parts) {
        std::cout << "[" << part << "] ";
    }
    std::cout << std::endl;
    std::cout << std::endl;

    // 测试字符串替换
    std::cout << "🔄 字符串替换测试:" << std::endl;
    std::string text = "The quick brown fox jumps over the lazy dog";
    std::cout << "  原文: \"" << text << "\"" << std::endl;
    std::cout << "  替换 'fox' -> 'cat': \"" 
              << StringUtils::replace(text, "fox", "cat") << "\"" << std::endl;
    std::cout << std::endl;

    // 测试前缀后缀判断
    std::cout << "🔍 前缀后缀测试:" << std::endl;
    std::string filename = "document.txt";
    std::cout << "  文件名: \"" << filename << "\"" << std::endl;
    std::cout << "  以 'doc' 开头: " 
              << (StringUtils::startsWith(filename, "doc") ? "是" : "否") << std::endl;
    std::cout << "  以 '.txt' 结尾: " 
              << (StringUtils::endsWith(filename, ".txt") ? "是" : "否") << std::endl;
    std::cout << std::endl;

    std::cout << "✅ 动态库使用演示完成！" << std::endl;

    return 0;
}
