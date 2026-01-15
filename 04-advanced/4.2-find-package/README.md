# 高级篇 4.2 - 外部库查找

## 📖 本节内容

学习如何使用 CMake 查找和使用外部库，包括 OpenSSL、Threads 等。

## 🎯 学习目标

- 掌握 `find_package()` 查找外部库
- 理解模块模式和配置模式
- 使用找到的库链接到目标
- 处理库未找到的情况

## 📂 文件结构

```
4.2-find-package/
├── CMakeLists.txt              # CMake配置
└── find_package_demo.cpp       # 演示程序
```

## 🔍 find_package 用法

### 基本语法

```cmake
find_package(<PackageName> [version] [REQUIRED] [COMPONENTS ...])
```

参数说明：
- `<PackageName>`: 包名称
- `[version]`: 要求的最低版本
- `REQUIRED`: 如果找不到则报错
- `COMPONENTS`: 需要的组件

### 查找结果变量

| 变量 | 说明 |
|-----|------|
| `<PackageName>_FOUND` | 是否找到 |
| `<PackageName>_VERSION` | 版本号 |
| `<PackageName>_INCLUDE_DIR` | 包含目录 |
| `<PackageName>_LIBRARIES` | 库文件 |

### 使用导入目标

现代 CMake 推荐使用导入目标：

```cmake
find_package(OpenSSL REQUIRED)
target_link_libraries(myapp PRIVATE OpenSSL::Crypto)
```

## 💻 构建与运行

```bash
cd 04-advanced/4.2-find-package
mkdir build && cd build

# 如果 OpenSSL 未安装在标准位置，需要指定路径
# cmake .. -DOPENSSL_ROOT_DIR=/path/to/openssl
cmake ..
cmake --build .
./find_package_demo
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(FindPackageDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找线程库
find_package(Threads REQUIRED)
add_compile_definitions(HAVE_THREADS)

# 查找 OpenSSL
find_package(OpenSSL REQUIRED)
add_compile_definitions(HAVE_OPENSSL)

# 创建可执行文件
add_executable(find_package_demo find_package_demo.cpp)

# 链接库
target_link_libraries(find_package_demo PRIVATE
    Threads::Threads
    OpenSSL::Crypto
)
```

## ➡️ 下一步

继续学习 [4.3 安装与导出](./4.3-install-export/README.md)
