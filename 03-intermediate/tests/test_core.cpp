/**
 * @file test_core.cpp
 * @brief 核心功能单元测试
 */

#include <iostream>
#include <cassert>
#include <vector>
#include "my_project/core.h"

using namespace MyProject;

void test_config() {
    std::cout << "测试 Config 类..." << std::endl;
    
    Config config;
    assert(config.getName() == "MyProject");
    assert(config.getVersion() == "1.0.0");
    assert(!config.isDebugMode());
    assert(config.getMaxThreads() == 4);
    
    config.setName("TestProject");
    config.setVersion("2.0.0");
    config.setDebugMode(true);
    config.setMaxThreads(8);
    
    assert(config.getName() == "TestProject");
    assert(config.getVersion() == "2.0.0");
    assert(config.isDebugMode());
    assert(config.getMaxThreads() == 8);
    
    std::cout << "  ✅ Config 测试通过" << std::endl;
}

void test_processor() {
    std::cout << "测试 Processor 类..." << std::endl;
    
    Config config;
    Processor processor("TestProcessor", &config);
    
    assert(processor.getName() == "TestProcessor");
    
    // 测试数据处理
    std::vector<int> data = {3, 1, 4, 1, 5, 9, 2, 6};
    std::vector<int> result;
    
    bool success = processor.process(data, result);
    assert(success);
    assert(result.size() == data.size());
    
    // 验证结果已排序
    for (size_t i = 1; i < result.size(); ++i) {
        assert(result[i-1] <= result[i]);
    }
    
    std::cout << "  ✅ Processor 测试通过" << std::endl;
}

void test_empty_data() {
    std::cout << "测试空数据处理..." << std::endl;
    
    Config config;
    Processor processor("EmptyTest", &config);
    
    std::vector<int> empty_data;
    std::vector<int> result;
    
    bool success = processor.process(empty_data, result);
    assert(!success);  // 空数据应该返回false
    assert(result.empty());
    
    std::cout << "  ✅ 空数据测试通过" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    单元测试 - 核心功能    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    try {
        test_config();
        test_processor();
        test_empty_data();
        
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "    所有测试通过！ ✅    " << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "测试失败: " << e.what() << std::endl;
        return 1;
    }
}
