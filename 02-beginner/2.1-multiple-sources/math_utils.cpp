/**
 * @file math_utils.cpp
 * @brief 数学工具库实现文件
 */

#include "math_utils.h"
#include <cmath>

namespace MathUtils {

    /**
     * @brief 计算阶乘的递归实现
     * @param n 非负整数
     * @return n 的阶乘
     */
    long long factorial(int n) {
        if (n < 0) {
            throw std::runtime_error("阶乘不能计算负数！");
        }
        
        if (n == 0 || n == 1) {
            return 1;
        }
        
        long long result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        
        return result;
    }

    /**
     * @brief 判断素数的实现
     * @param n 待检查的整数
     * @return true 如果是素数，否则false
     */
    bool isPrime(int n) {
        if (n <= 1) {
            return false;
        }
        
        if (n == 2) {
            return true;
        }
        
        if (n % 2 == 0) {
            return false;
        }
        
        // 只需要检查到平方根
        int sqrt_n = static_cast<int>(std::sqrt(n));
        for (int i = 3; i <= sqrt_n; i += 2) {
            if (n % i == 0) {
                return false;
            }
        }
        
        return true;
    }

} // namespace MathUtils
