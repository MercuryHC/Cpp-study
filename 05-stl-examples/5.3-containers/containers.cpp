/**
 * @file containers.cpp
 * @brief 常用容器演示程序
 * 
 * 演示C++ STL中常用容器的使用：
 * - std::vector: 动态数组
 * - std::list: 双向链表
 * - std::map/std::unordered_map: 映射表
 * - std::set/std::unordered_set: 集合
 * - std::string: 字符串
 * - std::optional: 可选值 (C++17)
 * - std::variant: 变体类型 (C++17)
 */

#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <string>
#include <algorithm>
#include <numeric>
#include <optional>
#include <variant>
#include <iomanip>

void printHeader(const std::string& title) {
    std::cout << std::endl;
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         " << title << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
}

void printFooter() {
    std::cout << "└─────────────────────────────────────┘" << std::endl;
}

void printSeparator() {
    std::cout << "├─────────────────────────────────────┤" << std::endl;
}

// 打印容器内容
template<typename T>
void printContainer(const std::string& name, const T& container) {
    std::cout << "│ " << std::left << std::setw(20) << name << ": [";
    bool first = true;
    for (const auto& elem : container) {
        if (!first) std::cout << ", ";
        std::cout << elem;
        first = false;
    }
    std::cout << "]" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    STL篇 - 常用容器演示    " << std::endl;
    std::cout << "========================================" << std::endl;

    // ========== 1. std::vector ==========
    {
        printHeader("std::vector - 动态数组");
        
        std::vector<int> vec = {1, 2, 3, 4, 5};
        
        printContainer("初始 vector", vec);
        
        // 添加元素
        vec.push_back(6);
        vec.push_back(7);
        printContainer("添加元素后", vec);
        
        // 插入元素
        vec.insert(vec.begin() + 2, 99);
        printContainer("插入元素后", vec);
        
        // 删除元素
        vec.pop_back();
        printContainer("删除末尾后", vec);
        
        // 排序
        std::sort(vec.begin(), vec.end());
        printContainer("排序后", vec);
        
        // 算法
        int sum = std::accumulate(vec.begin(), vec.end(), 0);
        std::cout << "│ 元素和: " << sum << std::endl;
        
        printFooter();
    }

    // ========== 2. std::list ==========
    {
        printHeader("std::list - 双向链表");
        
        std::list<std::string> lst = {"apple", "banana", "cherry"};
        
        printContainer("初始 list", lst);
        
        // 头部插入
        lst.push_front("date");
        printContainer("头部插入后", lst);
        
        // 尾部插入
        lst.push_back("elderberry");
        printContainer("尾部插入后", lst);
        
        // 中间插入
        auto it = lst.begin();
        std::advance(it, 2);
        lst.insert(it, "berry");
        printContainer("中间插入后", lst);
        
        // 删除
        lst.remove("berry");
        printContainer("删除 berry 后", lst);
        
        printFooter();
    }

    // ========== 3. std::map ==========
    {
        printHeader("std::map - 有序映射（红黑树）");
        
        std::map<std::string, int> scores;
        
        scores["Alice"] = 95;
        scores["Bob"] = 87;
        scores["Charlie"] = 92;
        scores["Diana"] = 88;
        
        std::cout << "│ 插入元素后（按键自动排序）:" << std::endl;
        for (const auto& [name, score] : scores) {
            std::cout << "│   " << name << ": " << score << std::endl;
        }
        
        // 查找
        auto it = scores.find("Bob");
        if (it != scores.end()) {
            std::cout << "│ Bob 的分数: " << it->second << std::endl;
        }
        
        // 遍历
        std::cout << "│ 所有键值对:" << std::endl;
        for (const auto& pair : scores) {
            std::cout << "│   " << pair.first << " -> " << pair.second << std::endl;
        }
        
        printFooter();
    }

    // ========== 4. std::unordered_map ==========
    {
        printHeader("std::unordered_map - 哈希映射");
        
        std::unordered_map<std::string, std::string> capitals;
        
        capitals["USA"] = "Washington";
        capitals["UK"] = "London";
        capitals["France"] = "Paris";
        capitals["Germany"] = "Berlin";
        capitals["Japan"] = "Tokyo";
        
        std::cout << "│ 插入元素后（无序）:" << std::endl;
        for (const auto& [country, city] : capitals) {
            std::cout << "│   " << country << " -> " << city << std::endl;
        }
        
        // 查找效率：O(1) 平均
        auto it = capitals.find("Japan");
        if (it != capitals.end()) {
            std::cout << "│ 日本首都: " << it->second << std::endl;
        }
        
        printFooter();
    }

    // ========== 5. std::set ==========
    {
        printHeader("std::set - 有序集合");
        
        std::set<int> numbers = {5, 2, 8, 1, 9, 3, 7, 4, 6};
        
        printContainer("初始 set（自动去重排序）", numbers);
        
        // 插入重复元素（不会重复）
        numbers.insert(5);
        numbers.insert(10);
        printContainer("插入 5, 10 后", numbers);
        
        // 检查元素是否存在
        std::cout << "│ 包含 5: " << (numbers.count(5) ? "是" : "否") << std::endl;
        std::cout << "│ 包含 99: " << (numbers.count(99) ? "是" : "否") << std::endl;
        
        printFooter();
    }

    // ========== 6. std::optional ==========
    {
        printHeader("std::optional - 可选值 (C++17)");
        
        std::optional<std::string> maybeString;
        
        std::cout << "│ 空 optional 是否有值: " 
                  << (maybeString.has_value() ? "是" : "否") << std::endl;
        
        maybeString = "Hello, STL!";
        std::cout << "│ 赋值后是否有值: "
                  << (maybeString.has_value() ? "是" : "否") << std::endl;
        
        // 获取值
        std::cout << "│ 值: " << maybeString.value_or("default") << std::endl;
        
        // 使用 emplace
        std::optional<int> maybeInt;
        maybeInt.emplace(42);
        std::cout << "│ emplace 后值: " << *maybeInt << std::endl;
        
        printFooter();
    }

    // ========== 7. std::variant ==========
    {
        printHeader("std::variant - 变体类型 (C++17)");
        
        using MyVariant = std::variant<int, double, std::string>;
        
        std::vector<MyVariant> variants;
        variants.push_back(42);
        variants.push_back(3.14);
        variants.push_back("Hello");
        
        std::cout << "│ 遍历 variant:" << std::endl;
        for (const auto& v : variants) {
            std::visit([](auto&& arg) {
                std::cout << "│   值: " << arg 
                          << " (类型: " << typeid(arg).name() << ")" << std::endl;
            }, v);
        }
        
        // 检查类型
        std::cout << "│ 当前类型索引: " << variants[0].index() << std::endl;
        
        printFooter();
    }

    // ========== 8. 容器适配器 ==========
    {
        printHeader("容器适配器 - stack/queue/priority_queue");
        
        // stack (LIFO)
        std::stack<int> st;
        st.push(1);
        st.push(2);
        st.push(3);
        std::cout << "│ Stack 顶部: " << st.top() << std::endl;
        st.pop();
        std::cout << "│ Pop 后顶部: " << st.top() << std::endl;
        
        // queue (FIFO)
        std::queue<int> q;
        q.push(1);
        q.push(2);
        q.push(3);
        std::cout << "│ Queue 前端: " << q.front() << std::endl;
        
        // priority_queue
        std::priority_queue<int> pq;
        pq.push(5);
        pq.push(1);
        pq.push(8);
        std::cout << "│ Priority Queue 顶部: " << pq.top() << std::endl;
        
        printFooter();
    }

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "✅ 常用容器演示完成！" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
