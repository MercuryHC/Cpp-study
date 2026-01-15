/**
 * @file main.cpp
 * @brief 主程序入口 - 演示多目录结构项目
 */

#include <iostream>
#include <vector>
#include "my_project/core.h"

// 版本信息（由CMake自动生成）
#include "version.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    中级篇 - 多目录结构项目演示    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 打印版本信息
    std::cout << "📦 项目信息:" << std::endl;
    std::cout << "  项目名称: " << PROJECT_NAME << std::endl;
    std::cout << "  版本: " << PROJECT_VERSION << std::endl;
    std::cout << "  构建时间: " << BUILD_TIME << std::endl;
    std::cout << std::endl;
    
    // 创建配置
    MyProject::Config config;
    config.setDebugMode(true);
    config.setMaxThreads(8);
    config.print();
    std::cout << std::endl;
    
    // 创建处理器
    MyProject::Processor processor("DataProcessor", &config);
    
    // 设置进度回调
    processor.setProgressCallback([](int current, int total) {
        int percent = (total > 0) ? (current * 100 / total) : 100;
        std::cout << "\r    处理进度: " << percent << "%" << std::flush;
    });
    
    // 准备测试数据
    std::vector<int> data = {64, 34, 25, 12, 22, 11, 90, 45, 67, 89, 33, 56, 78, 21, 43};
    std::vector<int> result;
    
    std::cout << "🔄 数据处理:" << std::endl;
    std::cout << "  原始数据: ";
    for (int val : data) std::cout << val << " ";
    std::cout << std::endl;
    
    // 执行处理
    if (processor.process(data, result)) {
        std::cout << std::endl;
        std::cout << "  处理结果: ";
        for (int val : result) std::cout << val << " ";
        std::cout << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "✅ 多目录结构项目演示完成！" << std::endl;
    std::cout << "  处理器名称: " << processor.getName() << std::endl;
    
    return 0;
}
