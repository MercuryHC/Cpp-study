/**
 * @file main.cpp
 * @brief 主程序入口 - 演示静态库的使用
 */

#include <iostream>
#include "logger.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    静态库使用演示 - 日志系统    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 使用日志功能
    LOG_INFO("程序启动");
    
    LOG_DEBUG("这是一条调试信息");
    LOG_INFO("这是一条普通信息");
    LOG_WARN("这是一条警告信息");
    LOG_ERROR("这是一条错误信息");
    
    std::cout << std::endl;
    LOG_INFO("程序正常退出");
    
    return 0;
}
