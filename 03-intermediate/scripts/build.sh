#!/bin/bash
# build.sh - 一键构建脚本

set -e  # 遇到错误立即退出

echo "=========================================="
echo "    CMake C++ 项目一键构建脚本    "
echo "=========================================="
echo ""

# 设置构建类型
BUILD_TYPE=${1:-Release}

echo "构建类型: $BUILD_TYPE"
echo ""

# 创建构建目录
if [ -d "build" ]; then
    echo "清理旧的构建目录..."
    rm -rf build
fi

echo "创建构建目录..."
mkdir -p build
cd build

# CMake 配置
echo "运行 CMake 配置..."
cmake -DCMAKE_BUILD_TYPE=$BUILD_TYPE ..

# 编译
echo "编译项目..."
cmake --build . --config $BUILD_TYPE

echo ""
echo "=========================================="
echo "    构建完成！    "
echo "=========================================="
echo ""
echo "运行测试:"
echo "  cd build && ctest"
echo ""
echo "运行程序:"
echo "  ./intermediate_demo"
echo ""
