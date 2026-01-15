/**
 * @file logger.h
 * @brief 日志库头文件
 * 
 * 提供简单的日志功能：
 * - 不同日志级别（INFO, WARNING, ERROR, DEBUG）
 * - 时间戳输出
 * - 可配置的输出目标
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include <ctime>
#include <sstream>

// 日志级别枚举
enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

// 全局日志级别变量
extern LogLevel g_log_level;

class Logger {
private:
    std::string component_;
    
public:
    explicit Logger(const std::string& component) : component_(component) {}
    
    // 格式化时间戳
    static std::string getTimestamp() {
        time_t now = time(nullptr);
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return std::string(buf);
    }
    
    // 获取日志级别字符串
    static const char* levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG:   return "DEBUG";
            case LogLevel::INFO:    return "INFO";
            case LogLevel::WARNING: return "WARNING";
            case LogLevel::ERROR:   return "ERROR";
            default:                return "UNKNOWN";
        }
    }
    
    // 通用日志函数
    void log(LogLevel level, const std::string& message) {
        if (level < g_log_level) return;
        
        std::cout << "[" << getTimestamp() << "] "
                  << "[" << levelToString(level) << "] "
                  << "[" << component_ << "] "
                  << message << std::endl;
    }
    
    // 便捷方法
    void debug(const std::string& message) { log(LogLevel::DEBUG, message); }
    void info(const std::string& message)  { log(LogLevel::INFO, message); }
    void warning(const std::string& message) { log(LogLevel::WARNING, message); }
    void error(const std::string& message)  { log(LogLevel::ERROR, message); }
};

// 便捷宏定义
#define LOG_DEBUG(msg) Logger("APP").debug(msg)
#define LOG_INFO(msg)  Logger("APP").info(msg)
#define LOG_WARN(msg)  Logger("APP").warning(msg)
#define LOG_ERROR(msg) Logger("APP").error(msg)

#endif // LOGGER_H
