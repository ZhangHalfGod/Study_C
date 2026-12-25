# Study C

从 Linux 应用开发中的具体问题出发，练习 C 语言。每次先在纸上推导，再运行程序，最后对照解析找出推理中断的地方。

## 01 · C 语言基础

| 课程 | 练习 | 验证 |
| --- | --- | --- |
| [第 1 课 · 指针、二级指针与指针数组](01_C语言基础/01_指针与二级指针/README.md) | [第 4 题 · 字符串与地址运算](01_C语言基础/01_指针与二级指针/练习.md) | [C 示例](01_C语言基础/01_指针与二级指针/pointers.c) · [答案与推导](01_C语言基础/01_指针与二级指针/答案.md) |

**上次进度**　已完成第 1～3 题的数值推导。先复盘第 3 题中 `*pp = &b` 改变了什么，再独立完成第 4 题。

## 在 Linux 里运行

在仓库根目录执行以下命令。需要支持 C11 的编译器。

```sh
mkdir -p build
cc -std=c11 -Wall -Wextra -Wpedantic -g -O0 \
  01_C语言基础/01_指针与二级指针/pointers.c -o build/pointers
./build/pointers -p 8080
```

## 在 Windows 里运行

打开 Visual Studio 的 x64 Native Tools Command Prompt，进入仓库根目录后执行。

```bat
if not exist build mkdir build
cl /nologo /std:c11 /W4 /utf-8 /Fo:build\pointers.obj /Fe:build\pointers.exe "01_C语言基础\01_指针与二级指针\pointers.c"
build\pointers.exe -p 8080
```

示例只在终端打印结果。这里的 `-p 8080` 用于观察命令行参数，程序不会监听端口。每次运行的地址可能不同，请比较地址之间的关系。
