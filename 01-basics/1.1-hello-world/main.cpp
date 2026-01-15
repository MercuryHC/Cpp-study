/**
 * @file main.cpp
 * @brief 第一个CMake项目 - Hello World
 * 
 * 这是最简单的C++程序，用于验证CMake构建系统是否正常工作。
 * 通过这个简单的程序，我们可以理解CMake的基本工作流程。
 */

#include <iostream>
#include <string>

// 使用标准命名空间，避免冗长的std::前缀
using namespace std;

int main() {
    // 输出欢迎信息
    cout << "========================================" << endl;
    cout << "    欢迎来到 CMake C++ 精通之路！    " << endl;
    cout << "========================================" << endl;
    cout << endl;
    
    // 打印程序信息
    cout << "程序名称: " << "Hello World" << endl;
    cout << "编译时间: " << __TIME__ << endl;
    cout << "编译日期: " << __DATE__ << endl;
    cout << "C++标准: " << __cplusplus << endl;
    cout << endl;
    
    // 演示基本输出
    string message = "Hello, CMake World!";
    cout << "消息: " << message << endl;
    cout << endl;
    
    // 结束提示
    cout << "✅ CMake构建成功！" << endl;
    cout << "📚 现在可以开始学习更复杂的CMake项目了。" << endl;
    cout << endl;
    
    return 0;
}
