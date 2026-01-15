/**
 * @file threading.cpp
 * @brief 多线程编程演示程序
 * 
 * 演示C++11及更高版本的多线程支持：
 * - std::thread: 创建和管理线程
 * - std::mutex: 互斥锁
 * - std::condition_variable: 条件变量
 * - std::future/std::promise: 异步操作
 * - std::async: 异步任务
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <vector>
#include <queue>
#include <chrono>
#include <atomic>
#include <random>

// 全局互斥锁
std::mutex print_mutex;

// 线程安全的打印函数
void safePrint(const std::string& message) {
    std::lock_guard<std::mutex> lock(print_mutex);
    std::cout << message << std::endl;
}

// ========== 1. 基本线程创建 ==========
void workerFunction(int id) {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    safePrint("│   线程 " + std::to_string(id) + " 完成工作");
}

// ========== 2. 互斥锁保护共享数据 ==========
class Counter {
private:
    int value_;
    std::mutex mutex_;
    
public:
    Counter() : value_(0) {}
    
    void increment() {
        std::lock_guard<std::mutex> lock(mutex_);
        value_++;
    }
    
    void decrement() {
        std::lock_guard<std::mutex> lock(mutex_);
        value_--;
    }
    
    int getValue() {
        std::lock_guard<std::mutex> lock(mutex_);
        return value_;
    }
};

// ========== 3. 条件变量实现生产者-消费者 ==========
class ProducerConsumer {
private:
    std::queue<int> queue_;
    std::mutex mutex_;
    std::condition_variable cond_;
    bool done_ = false;
    
public:
    void producer(int count) {
        for (int i = 0; i < count; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            
            std::unique_lock<std::mutex> lock(mutex_);
            queue_.push(i);
            safePrint("│   生产者: 生产了 " + std::to_string(i));
            
            lock.unlock();
            cond_.notify_one();
        }
        
        // 标记完成
        {
            std::lock_guard<std::mutex> lock(mutex_);
            done_ = true;
        }
        cond_.notify_all();
    }
    
    void consumer(int count) {
        int sum = 0;
        while (sum < count) {
            std::unique_lock<std::mutex> lock(mutex_);
            
            cond_.wait(lock, [this]() {
                return !queue_.empty() || done_;
            });
            
            while (!queue_.empty()) {
                int value = queue_.front();
                queue_.pop();
                sum++;
                safePrint("│   消费者: 消费了 " + std::to_string(value));
                lock.unlock();
                std::this_thread::sleep_for(std::chrono::milliseconds(30));
                lock.lock();
            }
        }
    }
};

// ========== 4. future 和 promise ==========
int calculateSum(int a, int b) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return a + b;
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
    std::cout << "    STL篇 - 多线程编程演示    " << std::endl;
    std::cout << "========================================" << std::endl;

    // ========== 1. 基本线程创建 ==========
    {
        printHeader("std::thread - 基本线程创建");
        
        std::cout << "│ 创建多个线程..." << std::endl;
        
        std::vector<std::thread> threads;
        const int num_threads = 4;
        
        for (int i = 0; i < num_threads; ++i) {
            threads.emplace_back(workerFunction, i);
        }
        
        std::cout << "│ 等待所有线程完成..." << std::endl;
        
        for (auto& t : threads) {
            t.join();
        }
        
        printFooter();
    }

    // ========== 2. 互斥锁 ==========
    {
        printHeader("std::mutex - 互斥锁保护共享数据");
        
        Counter counter;
        const int num_increments = 1000;
        
        std::thread t1([&counter]() {
            for (int i = 0; i < num_increments; ++i) {
                counter.increment();
            }
        });
        
        std::thread t2([&counter]() {
            for (int i = 0; i < num_increments; ++i) {
                counter.decrement();
            }
        });
        
        t1.join();
        t2.join();
        
        std::cout << "│ 最终计数: " << counter.getValue() << std::endl;
        std::cout << "│ 预期结果: 0" << std::endl;
        
        printFooter();
    }

    // ========== 3. 条件变量 ==========
    {
        printHeader("std::condition_variable - 生产者-消费者");
        
        ProducerConsumer pc;
        const int total_items = 5;
        
        std::thread producerThread(&ProducerConsumer::producer, &pc, total_items);
        std::thread consumerThread(&ProducerConsumer::consumer, &pc, total_items);
        
        producerThread.join();
        consumerThread.join();
        
        printFooter();
    }

    // ========== 4. future/promise ==========
    {
        printHeader("std::future/std::promise - 异步操作");
        
        std::cout << "│ 创建异步任务..." << std::endl;
        
        std::future<int> future = std::async(std::launch::async, 
                                             calculateSum, 100, 200);
        
        std::cout << "│ 等待结果..." << std::endl;
        int result = future.get();
        
        std::cout << "│ 计算结果: 100 + 200 = " << result << std::endl;
        
        printFooter();
    }

    // ========== 5. std::async ==========
    {
        printHeader("std::async - 异步任务简化");
        
        std::cout << "│ 启动多个异步任务..." << std::endl;
        
        auto task1 = std::async(std::launch::async, []() {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            return 42;
        });
        
        auto task2 = std::async(std::launch::async, []() {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            return "Hello";
        });
        
        std::cout << "│ 任务1结果: " << task1.get() << std::endl;
        std::cout << "│ 任务2结果: " << task2.get() << std::endl;
        
        printFooter();
    }

    // ========== 6. 原子操作 ==========
    {
        printHeader("std::atomic - 原子操作");
        
        std::atomic<int> atomic_counter(0);
        const int num_operations = 10000;
        
        auto atomicWorker = [&atomic_counter]() {
            for (int i = 0; i < num_operations; ++i) {
                atomic_counter++;
            }
        };
        
        std::thread t1(atomicWorker);
        std::thread t2(atomicWorker);
        
        t1.join();
        t2.join();
        
        std::cout << "│ 原子计数器最终值: " << atomic_counter.load() << std::endl;
        std::cout << "│ 预期结果: " << (2 * num_operations) << std::endl;
        
        printFooter();
    }

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "✅ 多线程编程演示完成！" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
