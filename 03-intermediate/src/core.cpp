/**
 * @file core.cpp
 * @brief 核心功能实现
 */

#include "my_project/core.h"
#include <iostream>
#include <algorithm>
#include <numeric>

namespace MyProject {

    // ========== Config 实现 ==========
    
    Config::Config() 
        : name_("MyProject"), version_("1.0.0"), debug_mode_(false), max_threads_(4) {}
    
    void Config::setName(const std::string& name) {
        name_ = name;
    }
    
    void Config::setVersion(const std::string& version) {
        version_ = version;
    }
    
    void Config::setDebugMode(bool mode) {
        debug_mode_ = mode;
    }
    
    void Config::setMaxThreads(int threads) {
        max_threads_ = std::max(1, threads);
    }
    
    const std::string& Config::getName() const {
        return name_;
    }
    
    const std::string& Config::getVersion() const {
        return version_;
    }
    
    bool Config::isDebugMode() const {
        return debug_mode_;
    }
    
    int Config::getMaxThreads() const {
        return max_threads_;
    }
    
    void Config::print() const {
        std::cout << "  项目名称: " << name_ << std::endl;
        std::cout << "  版本: " << version_ << std::endl;
        std::cout << "  调试模式: " << (debug_mode_ ? "启用" : "禁用") << std::endl;
        std::cout << "  最大线程数: " << max_threads_ << std::endl;
    }

    // ========== Processor 实现 ==========
    
    Processor::Processor(const std::string& name, Config* config)
        : name_(name), config_(config), progress_callback_(nullptr) {}
    
    void Processor::setConfig(Config* config) {
        config_ = config;
    }
    
    bool Processor::process(const std::vector<int>& data, std::vector<int>& result) {
        if (data.empty()) {
            return false;
        }
        
        result = data;
        
        // 简单的数据处理：排序
        std::sort(result.begin(), result.end());
        
        // 报告进度
        if (progress_callback_) {
            progress_callback_(0, result.size());
            progress_callback_(result.size(), result.size());
        }
        
        return true;
    }
    
    void Processor::setProgressCallback(ProgressCallback callback) {
        progress_callback_ = callback;
    }
    
    const std::string& Processor::getName() const {
        return name_;
    }

} // namespace MyProject
