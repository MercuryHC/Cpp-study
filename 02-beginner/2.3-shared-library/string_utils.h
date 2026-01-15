/**
 * @file string_utils.h
 * @brief 字符串工具库头文件
 * 
 * 提供常用的字符串处理功能：
 * - 大小写转换
 * - 字符串修剪
 * - 字符串分割
 * - 字符串替换
 */

#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>

#ifdef _WIN32
    #ifdef STRING_UTILS_EXPORT
        #define STRING_UTILS_API __declspec(dllexport)
    #else
        #define STRING_UTILS_API __declspec(dllimport)
    #endif
#else
    #define STRING_UTILS_API
#endif

namespace StringUtils {

    /**
     * @brief 字符串转大写
     * @param str 输入字符串
     * @return 转换后的大写字符串
     */
    std::string toUpper(const std::string& str);

    /**
     * @brief 字符串转小写
     * @param str 输入字符串
     * @return 转换后的小写字符串
     */
    std::string toLower(const std::string& str);

    /**
     * @brief 去除字符串两端的空白字符
     * @param str 输入字符串
     * @return 修剪后的字符串
     */
    std::string trim(const std::string& str);

    /**
     * @brief 按分隔符分割字符串
     * @param str 输入字符串
     * @param delimiter 分隔符
     * @return 分割后的字符串向量
     */
    std::vector<std::string> split(const std::string& str, char delimiter);

    /**
     * @brief 字符串替换
     * @param str 输入字符串
     * @param from 被替换的子串
     * @param to 替换成的子串
     * @return 替换后的字符串
     */
    std::string replace(const std::string& str, const std::string& from, const std::string& to);

    /**
     * @brief 判断字符串是否以指定前缀开头
     * @param str 输入字符串
     * @param prefix 前缀
     * @return 如果以指定前缀开头返回true
     */
    bool startsWith(const std::string& str, const std::string& prefix);

    /**
     * @brief 判断字符串是否以指定后缀结尾
     * @param str 输入字符串
     * @param suffix 后缀
     * @return 如果以指定后缀结尾返回true
     */
    bool endsWith(const std::string& str, const std::string& suffix);

} // namespace StringUtils

#endif // STRING_UTILS_H
