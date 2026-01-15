# 初级篇 2.3 - 动态库创建与使用

## 📖 本节内容

学习如何在 CMake 中创建动态库（共享库），并将其链接到可执行文件。

## 🎯 学习目标

- 掌握 `add_library()` 创建动态库
- 理解动态库的版本控制（VERSION/SOVERSION）
- 学会设置 RPATH 以解决运行时库搜索问题
- 理解动态库和静态库的区别

## 📂 文件结构

```
2.3-shared-library/
├── CMakeLists.txt        # CMake配置
├── string_utils.h        # 库头文件
├── string_utils.cpp      # 库实现
├── main.cpp              # 主程序源码
└── libstring_utils.so    # 编译生成的动态库
```

## 🔍 核心概念详解

### 1. 创建动态库

```cmake
add_library(string_utils SHARED
    string_utils.cpp
    string_utils.h
)
```

`SHARED` 关键字表示创建动态库：
- **Linux**: 生成 `libstring_utils.so`
- **macOS**: 生成 `libstring_utils.dylib`
- **Windows**: 生成 `string_utils.dll`

### 2. 动态库版本控制

```cmake
set_target_properties(string_utils PROPERTIES
    VERSION "1.0.0"     # 完整版本号
    SOVERSION "1"       # 接口版本号
    OUTPUT_NAME "string_utils"
)
```

版本控制说明：
- `VERSION`: 完整版本，CMake 会创建 `libstring_utils.so.1.0.0` 和符号链接 `libstring_utils.so`
- `SOVERSION`: 接口版本，用于符号链接 `libstring_utils.so.1`

### 3. RPATH 设置

运行时库搜索路径是动态库的关键配置：

```cmake
set_target_properties(shared_demo PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
)
```

`$ORIGIN` 表示可执行文件所在目录，这样动态库和可执行文件在同一目录时可以直接运行。

### 4. 动态库加载方式

动态库有两种链接方式：

**方式1：隐式加载（编译时链接）**
```cmake
target_link_libraries(shared_demo PRIVATE string_utils)
```

**方式2：运行时加载（显式加载）**
```cpp
#include <dlfcn.h>

void* handle = dlopen("./libstring_utils.so", RTLD_LAZY);
if (handle) {
    // 使用库函数
    dlclose(handle);
}
```

### 5. 符号导出（Windows 必需）

在 Windows 上，需要显式导出符号：

```cpp
// 在头文件中
#ifdef _WIN32
    #ifdef STRING_UTILS_EXPORT
        #define STRING_UTILS_API __declspec(dllexport)
    #else
        #define STRING_UTILS_API __declspec(dllimport)
    #endif
#else
    #define STRING_UTILS_API
#endif
```

## 💻 构建与运行

```bash
cd 02-beginner/2.3-shared-library
mkdir build && cd build
cmake ..
cmake --build .
cd ..
./shared_demo  # 确保动态库在同一目录
```

输出示例：
```
========================================
    动态库使用演示 - 字符串工具    
========================================

🔤 字符串转换测试:
  原文: "Hello, World!"
  大写: "HELLO, WORLD!"
  小写: "hello, world!"

✂️ 字符串修剪测试:
  原文: "   Hello, CMake!   "
  修剪后: "Hello, CMake!"

📐 字符串分割测试:
  原文: "apple,banana,cherry,date"
  分割结果: [apple] [banana] [cherry] [date]

✅ 动态库使用演示完成！
```

## 📊 动态库构建与运行流程

```mermaid
graph TD
    A[string_utils.cpp] --> B[编译器]
    C[string_utils.h] --> B
    B --> D[动态库<br/>libstring_utils.so]
    
    E[main.cpp] --> F[编译器]
    F --> G[目标文件 main.o]
    G --> H[链接器]
    D --> H
    H --> I[可执行文件 shared_demo]
    
    I -.->|运行时加载| D
    
    style D fill:#fff3e0,stroke:#e65100
    style I fill:#c8e6c9,stroke:#388e3c
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(SharedLibraryDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 创建动态库
add_library(string_utils SHARED
    string_utils.cpp
    string_utils.h
)

# 版本控制
set_target_properties(string_utils PROPERTIES
    VERSION "1.0.0"
    SOVERSION "1"
)

target_include_directories(string_utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 创建可执行文件
add_executable(shared_demo main.cpp)

# RPATH设置
set_target_properties(shared_demo PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
)

target_link_libraries(shared_demo PRIVATE string_utils)
```

## 🎓 练习题

1. **版本升级**: 将库版本改为 2.0.0
2. **显式加载**: 使用 `dlopen` 动态加载库
3. **混合使用**: 同时创建静态库和动态库

## ✅ 常见问题

### Q: 运行时找不到动态库？
A: 检查 RPATH 设置或使用 LD_LIBRARY_PATH

### Q: Windows 上程序无法启动？
A: 确保 DLL 文件在可执行文件同目录或系统 PATH 中

### Q: 符号未定义错误？
A: 检查符号导出宏是否正确设置

## ➡️ 下一步

完成初级篇后，进入 [03-中级篇](../03-intermediate/README.md) 学习多目录结构和测试集成。
