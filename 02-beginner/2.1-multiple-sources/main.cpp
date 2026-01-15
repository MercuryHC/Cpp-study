/**
 * @file main.cpp
 * @brief 主程序入口
 * 
 * 演示多源文件项目的使用：
 * - 调用math_utils库进行数学运算
 * - 展示程序执行结果
 */

#include <iostream>
#include <vector>
#include "math_utils.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    多源文件项目演示 - 数学工具库    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // 基本运算测试
    std::cout << "📊 基本运算测试:" << std::endl;
    std::cout << "  10 + 5 = " << MathUtils::add(10, 5) << std::endl;
    std::cout << "  10 - 5 = " << MathUtils::subtract(10, 5) << std::endl;
    std::cout << "  10 × 5 = " << MathUtils::multiply(10, 5) << std::endl;
    std::cout << "  10 ÷ 5 = " << MathUtils::divide(10, 5) << std::endl;
    std::cout << std::endl;

    // 最大值/最小值测试
    std::cout << "🔍 最大值/最小值测试:" << std::endl;
    std::cout << "  max(100, 200) = " << MathUtils::max(100, 200) << std::endl;
    std::cout << "  min(100, 200) = " << MathUtils::min(100, 200) << std::endl;
    std::cout << std::endl;

    // 阶乘测试
    std::cout << "🔢 阶乘计算测试:" << std::endl;
    for (int i = 0; i <= 10; ++i) {
        try {
            std::cout << "  " << i << "! = " << MathUtils::factorial(i) << std::endl;
        } catch (const std::exception& e) {
            std::cout << "  错误: " << e.what() << std::endl;
        }
    }
    std::cout << std::endl;

    // 素数判断测试
    std::cout << "✨ 素数判断测试 (1-20):" << std::endl;
    std::vector<int> primes;
    for (int i = 1; i <= 20; ++i) {
        if (MathUtils::isPrime(i)) {
            primes.push_back(i);
        }
    }
    
    std::cout << "  素数: ";
    for (size_t i = 0; i < primes.size(); ++i) {
        std::cout << primes[i];
        if (i < primes.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
    std::cout << std::endl;

    // 偶数判断测试
    std::cout << "🔔 偶数判断测试 (1-10):" << std::endl;
    for (int i = 1; i <= 10; ++i) {
        std::cout << "  " << i << " 是"
                  << (MathUtils::isEven(i) ? "" : " 不是")
                  << " 偶数" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "✅ 多源文件项目演示完成！" << std::endl;

    return 0;
}
