# 初级篇 02-beginner - 目录

本篇将学习 CMake 的初级内容，包括多源文件管理和库的使用。

## 📂 章节内容

### [2.1 多源文件编译](./2.1-multiple-sources/README.md)

学习如何在 CMake 项目中管理多个源文件。

**主要内容：**
- `set()` 指令管理源文件列表
- `file(GLOB)` 自动收集源文件
- 头文件和源文件的组织

### [2.2 静态库使用](./2.2-static-library/README.md)

学习如何创建和使用静态库。

**主要内容：**
- `add_library()` 创建静态库
- `target_include_directories()` 设置包含目录
- `target_link_libraries()` 链接库

### [2.3 动态库使用](./2.3-shared-library/README.md)

学习如何创建和使用动态库（共享库）。

**主要内容：**
- `add_library(... SHARED)` 创建动态库
- 版本控制（VERSION/SOVERSION）
- RPATH 设置

## 📊 学习路径

```mermaid
graph LR
    A[单文件项目] --> B[多源文件]
    B --> C[静态库]
    C --> D[动态库]
    
    style B fill:#e3f2fd,stroke:#1976d2
    style C fill:#c8e6c9,stroke:#388e3c
    style D fill:#fff3e0,stroke:#e65100
```

## 🎯 技能要求

完成本篇后，你应该能够：
- [ ] 管理包含多个源文件的 CMake 项目
- [ ] 创建并使用静态库
- [ ] 创建并使用动态库
- [ ] 理解库链接的 PUBLIC/PRIVATE/INTERFACE

## ➡️ 下一步

完成初级篇后，进入 [03-中级篇](../03-intermediate/README.md)
