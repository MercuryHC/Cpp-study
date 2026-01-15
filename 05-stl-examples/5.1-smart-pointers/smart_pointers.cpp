/**
 * @file smart_pointers.cpp
 * @brief 智能指针演示程序
 * 
 * 演示C++中各种智能指针的使用：
 * - std::unique_ptr: 独占所有权
 * - std::shared_ptr: 共享所有权
 * - std::weak_ptr: 弱引用（解决循环引用）
 * - 自定义删除器
 */

#include <iostream>
#include <memory>
#include <vector>
#include <string>

// 演示类：资源管理器
class ResourceManager {
private:
    std::string name_;
    int* resource_;  // 模拟资源（内存）
    
public:
    ResourceManager(const std::string& name, int size) : name_(name) {
        resource_ = new int[size];
        std::cout << "  [ResourceManager] 创建资源: " << name_ 
                  << " (大小: " << size << ")" << std::endl;
    }
    
    ~ResourceManager() {
        std::cout << "  [ResourceManager] 销毁资源: " << name_ << std::endl;
        delete[] resource_;
    }
    
    void use() const {
        std::cout << "  [ResourceManager] 使用资源: " << name_ << std::endl;
    }
    
    const std::string& getName() const { return name_; }
};

// 自定义删除器示例
void customDeleter(ResourceManager* ptr) {
    std::cout << "  [自定义删除器] 释放 ResourceManager" << std::endl;
    delete ptr;
}

void printHeader(const std::string& title) {
    std::cout << std::endl;
    std::cout << "┌─────────────────────────────────────┐" << std::endl;
    std::cout << "│         " << title << std::endl;
    std::cout << "├─────────────────────────────────────┤" << std::endl;
}

void printFooter() {
    std::cout << "└─────────────────────────────────────┘" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    STL篇 - 智能指针演示    " << std::endl;
    std::cout << "========================================" << std::endl;

    // ========== 1. std::unique_ptr ==========
    {
        printHeader("std::unique_ptr - 独占所有权");
        
        std::cout << "│ 创建 unique_ptr" << std::endl;
        std::unique_ptr<ResourceManager> unique_ptr = 
            std::make_unique<ResourceManager>("UniqueResource", 100);
        
        std::cout << "│ 使用资源" << std::endl;
        unique_ptr->use();
        
        std::cout << "│ 获取原始指针" << std::endl;
        ResourceManager* raw_ptr = unique_ptr.get();
        raw_ptr->use();
        
        std::cout << "│ 释放所有权（move）" << std::endl;
        std::unique_ptr<ResourceManager> moved_ptr = std::move(unique_ptr);
        if (!unique_ptr) {
            std::cout << "│   原 unique_ptr 为空" << std::endl;
        }
        moved_ptr->use();
        
        std::cout << "│ 作用域结束，自动释放" << std::endl;
        printFooter();
    }

    // ========== 2. std::shared_ptr ==========
    {
        printHeader("std::shared_ptr - 共享所有权");
        
        std::cout << "│ 创建 shared_ptr" << std::endl;
        std::shared_ptr<ResourceManager> shared_ptr1 = 
            std::make_shared<ResourceManager>("SharedResource", 200);
        
        std::cout << "│ 引用计数: " << shared_ptr1.use_count() << std::endl;
        
        std::cout << "│ 复制 shared_ptr（引用计数增加）" << std::endl;
        std::shared_ptr<ResourceManager> shared_ptr2 = shared_ptr1;
        std::cout << "│   引用计数: " << shared_ptr1.use_count() << std::endl;
        
        std::cout << "│ 共享使用" << std::endl;
        shared_ptr1->use();
        shared_ptr2->use();
        
        std::cout << "│ 释放一个 shared_ptr" << std::endl;
        shared_ptr2.reset();
        std::cout << "│   引用计数: " << shared_ptr1.use_count() << std::endl;
        
        std::cout << "│ 作用域结束，计数为0，自动释放" << std::endl;
        printFooter();
    }

    // ========== 3. std::weak_ptr ==========
    {
        printHeader("std::weak_ptr - 弱引用");
        
        std::cout << "│ 创建 shared_ptr" << std::endl;
        std::shared_ptr<ResourceManager> owner_ptr = 
            std::make_shared<ResourceManager>("WeakResource", 300);
        
        std::cout << "│ 创建 weak_ptr" << std::endl;
        std::weak_ptr<ResourceManager> weak_ptr = owner_ptr;
        
        std::cout << "│ 引用计数: " << owner_ptr.use_count() << std::endl;
        
        std::cout << "│ 检查 weak_ptr 是否有效" << std::endl;
        if (auto locked = weak_ptr.lock()) {
            std::cout << "│   weak_ptr 有效，使用资源" << std::endl;
            locked->use();
        }
        
        std::cout << "│ 释放 owner_ptr" << std::endl;
        owner_ptr.reset();
        
        std::cout << "│ 再次检查 weak_ptr" << std::endl;
        if (weak_ptr.expired()) {
            std::cout << "│   weak_ptr 已过期" << std::endl;
        }
        
        printFooter();
    }

    // ========== 4. 自定义删除器 ==========
    {
        printHeader("自定义删除器");
        
        std::cout << "│ 使用自定义删除器创建 unique_ptr" << std::endl;
        std::unique_ptr<ResourceManager, decltype(&customDeleter)> 
            custom_ptr(new ResourceManager("CustomDeleter", 400), customDeleter);
        
        custom_ptr->use();
        
        std::cout << "│ 作用域结束，调用自定义删除器" << std::endl;
        printFooter();
    }

    // ========== 5. 智能指针在容器中的使用 ==========
    {
        printHeader("智能指针在容器中的使用");
        
        std::cout << "│ 创建包含智能指针的 vector" << std::endl;
        std::vector<std::unique_ptr<ResourceManager>> resources;
        
        std::cout << "│ 添加资源" << std::endl;
        resources.push_back(std::make_unique<ResourceManager>("VecResource1", 10));
        resources.push_back(std::make_unique<ResourceManager>("VecResource2", 20));
        
        std::cout << "│ 使用资源" << std::endl;
        for (const auto& res : resources) {
            res->use();
        }
        
        std::cout << "│ 作用域结束，所有资源自动释放" << std::endl;
        printFooter();
    }

    // ========== 6. 工厂模式示例 ==========
    {
        printHeader("工厂模式 - 使用 shared_ptr");
        
        std::cout << "│ 创建对象池" << std::endl;
        std::vector<std::shared_ptr<ResourceManager>> pool;
        
        auto createResource = [&](const std::string& name, int size) {
            return std::make_shared<ResourceManager>(name, size);
        };
        
        pool.push_back(createResource("PoolResource1", 50));
        pool.push_back(createResource("PoolResource2", 60));
        
        std::cout << "│ 池中资源数量: " << pool.size() << std::endl;
        std::cout << "│ 所有资源引用计数: " << pool[0].use_count() << std::endl;
        
        printFooter();
    }

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "✅ 智能指针演示完成！" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
