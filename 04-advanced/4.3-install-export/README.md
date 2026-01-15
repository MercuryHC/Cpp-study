# 高级篇 4.3 - 安装与导出

## 📖 本节内容

学习如何安装库和可执行文件，以及如何导出库供其他 CMake 项目使用。

## 🎯 学习目标

- 掌握 `install()` 安装文件
- 使用 `export()` 导出库
- 创建 Config.cmake 配置文件
- 理解安装路径的配置

## 📂 文件结构

```
4.3-install-export/
├── CMakeLists.txt                  # CMake配置
├── my_library.h                    # 库头文件
├── my_library.cpp                  # 库实现
├── install_export_demo.cpp         # 演示程序
└── my_library-config.cmake.in      # 配置模板
```

## 🔍 核心概念

### 安装指令

```cmake
# 安装文件
install(FILES file.h DESTINATION include)

# 安装目标（库/可执行文件）
install(TARGETS my_library
    ARCHIVE DESTINATION lib      # 静态库
    LIBRARY DESTINATION lib      # 动态库
    RUNTIME DESTINATION bin      # 可执行文件/DLL
)

# 安装目录
install(DIRECTORY include/ DESTINATION include)
```

### 导出库

```cmake
# 导出目标供其他项目使用
export(TARGETS my_library FILE my_library_export.cmake)

# 创建 Config.cmake
configure_file(config.cmake.in config.cmake @ONLY)
install(FILES config.cmake DESTINATION cmake)
```

## 💻 构建与安装

```bash
cd 04-advanced/4.3-install-export
mkdir build && cd build
cmake ..
cmake --build .

# 安装到系统（需要root权限）
sudo cmake --install .

# 安装到自定义目录
cmake --install . --prefix /path/to/install
```

## 📝 完整 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(InstallExportDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# 创建库
add_library(my_library STATIC my_library.cpp my_library.h)
set_target_properties(my_library PROPERTIES VERSION "1.0.0")
export(TARGETS my_library FILE my_library_export.cmake)

# 创建可执行文件
add_executable(install_export_demo install_export_demo.cpp)
target_link_libraries(install_export_demo PRIVATE my_library)

# 安装配置
install(FILES my_library.h DESTINATION include)
install(TARGETS my_library ARCHIVE DESTINATION lib)
install(TARGETS install_export_demo RUNTIME DESTINATION bin)
install(FILES my_library_export.cmake DESTINATION cmake)
```

## ➡️ 下一步

完成高级篇后，进入 [05-STL库使用篇](../05-stl-examples/5.1-smart-pointers/README.md)
