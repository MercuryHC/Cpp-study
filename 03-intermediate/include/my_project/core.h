/**
 * @file core.h
 * @brief 核心功能头文件
 * 
 * 定义项目核心数据结构：
 * - Config 配置类
 * - Processor 处理器类
 */

#ifndef CORE_H
#define CORE_H

#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace MyProject {

    /**
     * @brief 应用配置类
     */
    class Config {
    private:
        std::string name_;
        std::string version_;
        bool debug_mode_;
        int max_threads_;
        
    public:
        Config();
        
        void setName(const std::string& name);
        void setVersion(const std::string& version);
        void setDebugMode(bool mode);
        void setMaxThreads(int threads);
        
        const std::string& getName() const;
        const std::string& getVersion() const;
        bool isDebugMode() const;
        int getMaxThreads() const;
        
        void print() const;
    };

    /**
     * @brief 数据处理器类
     */
    class Processor {
    private:
        std::string name_;
        Config* config_;
        
    public:
        explicit Processor(const std::string& name, Config* config = nullptr);
        
        void setConfig(Config* config);
        
        // 处理数据
        bool process(const std::vector<int>& data, std::vector<int>& result);
        
        // 回调函数类型
        using ProgressCallback = std::function<void(int, int)>;
        void setProgressCallback(ProgressCallback callback);
        
        const std::string& getName() const;
        
    private:
        ProgressCallback progress_callback_;
    };

} // namespace MyProject

#endif // CORE_H
