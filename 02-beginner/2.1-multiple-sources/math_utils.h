/**
 * @file math_utils.h
 * @brief 数学工具库头文件
 * 
 * 包含基本的数学运算函数：
 * - 加法、减法、乘法、除法
 * - 最大值、最小值
 * - 阶乘计算
 */

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <iostream>
#include <stdexcept>

// 防止C++名称修饰问题
#ifdef _WIN32
    #ifdef MATH_UTILS_EXPORT
        #define MATH_UTILS_API __declspec(dllexport)
    #else
        #define MATH_UTILS_API __declspec(dllimport)
    #endif
#else
    #define MATH_UTILS_API
#endif

namespace MathUtils {

    /**
     * @brief 加法运算
     * @param a 操作数A
     * @param b 操作数B
     * @return a + b 的结果
     */
    inline int add(int a, int b) {
        return a + b;
    }

    /**
     * @brief 减法运算
     * @param a 操作数A
     * @param b 操作数B
     * @return a - b 的结果
     */
    inline int subtract(int a, int b) {
        return a - b;
    }

    /**
     * @brief 乘法运算
     * @param a 操作数A
     * @param b 操作数B
     * @return a * b 的结果
     */
    inline int multiply(int a, int b) {
        return a * b;
    }

    /**
     * @brief 除法运算
     * @param a 被除数
     * @param b 除数
     * @return a / b 的结果
     * @throws std::runtime_error 如果除数为0
     */
    inline double divide(int a, int b) {
        if (b == 0) {
            throw std::runtime_error("除数不能为零！");
        }
        return static_cast<double>(a) / b;
    }

    /**
     * @brief 获取两个数中的最大值
     * @param a 第一个数
     * @param b 第二个数
     * @return 较大的那个数
     */
    inline int max(int a, int b) {
        return (a > b) ? a : b;
    }

    /**
     * @brief 获取两个数中的最小值
     * @param a 第一个数
     * @param b 第二个数
     * @return 较小的那个数
     */
    inline int min(int a, int b) {
        return (a < b) ? a : b;
    }

    /**
     * @brief 计算阶乘
     * @param n 非负整数
     * @return n 的阶乘
     * @throws std::runtime_error 如果n为负数
     */
    long long factorial(int n);

    /**
     * @brief 判断是否为偶数
     * @param n 待检查的整数
     * @return true 如果是偶数，否则false
     */
    inline bool isEven(int n) {
        return n % 2 == 0;
    }

    /**
     * @brief 判断是否为素数
     * @param n 待检查的整数
     * @return true 如果是素数，否则false
     */
    bool isPrime(int n);

} // namespace MathUtils

#endif // MATH_UTILS_H
