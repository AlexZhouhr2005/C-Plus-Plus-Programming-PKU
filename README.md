<div align="center">

# 💻 C++ Programming Course · PKU

### 课程内容、代码模板与编程作业

<br>

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Chapters](https://img.shields.io/badge/Chapters-10-2EA44F?style=for-the-badge)
![Assignments](https://img.shields.io/badge/Assignments-42-D97706?style=for-the-badge)
![Notes](https://img.shields.io/badge/Notes-11-7C3AED?style=for-the-badge&logo=obsidian&logoColor=white)

![Object Oriented](https://img.shields.io/badge/Object--Oriented-Programming-1F6FEB?style=flat-square)
![Templates](https://img.shields.io/badge/Generic-Templates-6F42C1?style=flat-square)
![STL](https://img.shields.io/badge/Standard-Template_Library-00897B?style=flat-square)
![VS Code](https://img.shields.io/badge/Editor-VS_Code-007ACC?style=flat-square&logo=visualstudiocode&logoColor=white)

[仓库简介](#repository-overview) ·
[课程内容](#course-content) ·
[编程作业](#assignments) ·
[仓库结构](#repository-structure) ·
[快速开始](#quick-start)

</div>

---

<a id="repository-overview"></a>

## 📖 仓库简介

这是我学习**北京大学郭炜老师 C++ 程序设计课程**的个人课程仓库。

仓库按课程章节整理学习笔记，保留关键代码、行尾注释和重要运行结果；同时收录课程 OJ 编程作业，用于巩固语法、理解面向对象机制并练习标准模板库。

### ✨ 仓库内容

| 内容 | 数量 | 说明 |
| --- | ---: | --- |
| 📘 课程章节 | **10** | 从 C 到 C++，再到模板与 STL |
| 📝 Markdown 笔记 | **11** | 1 份总目录与 10 份章节笔记 |
| 💻 C++ 编程作业 | **42** | 题干、输入输出、OJ 链接与参考实现 |
| 🗂️ 章末代码模板 | **10** | 集中回顾本章核心语法与使用流程 |

---

<a id="course-content"></a>

## 🗺️ 课程内容

[🧭 查看完整目录与小节导航](Notes/00目录导航.md)

| 章节 | 主题 | 核心内容 | 笔记 |
| :---: | --- | --- | :---: |
| 01 | 从 C 到 C++ | 引用、`const`、动态内存、内联函数、函数重载与缺省参数 | [📘 阅读](Notes/01从C到C%2B%2B.md) |
| 02 | 类和对象（2） | 访问范围、成员函数重载、构造函数、复制与类型转换构造函数、析构函数 | [📘 阅读](Notes/02类和对象%282%29.md) |
| 03 | 类和对象（3） | `this` 指针、静态成员、封闭类、友元与常量成员函数 | [📘 阅读](Notes/03类和对象%283%29.md) |
| 04 | 运算符重载 | 重载规则、赋值、流输入输出、类型转换 | [📘 阅读](Notes/04运算重载符.md) |
| 05 | 继承和派生 | 继承与复合、成员覆盖、保护成员、派生类构造与赋值兼容 | [📘 阅读](Notes/05继承与派生.md) |
| 06 | 虚函数和多态 | 虚函数、动态联编、虚函数表、虚析构函数与抽象类 | [📘 阅读](Notes/06多态.md) |
| 07 | 输入输出、文件操作与模板 | 流类、格式化输出、文件读写、函数模板与类模板 | [📘 阅读](Notes/07输入输出、文件操作与模板.md) |
| 08 | `string` 类与标准模板库 STL（一） | `string`、字符串流、STL 基本概念、容器、迭代器与函数对象 | [📘 阅读](Notes/08标准模版库STL（一）.md) |
| 09 | 标准模板库 STL（二） | 关联容器、容器适配器、STL 算法与 `bitset` | [📘 阅读](Notes/09标准模版库STL（二）.md) |
| 10 | C++ 高级主题 | C++11 新特性、类型转换、异常处理与运行时类型信息 | [📘 阅读](Notes/10C%2B%2B高级主题.md) |

> [!TIP]
> 如果已经有一段时间没有复习，可以先打开每章末尾的「代码模板」，再回到对应小节查看详细解释。

---

<a id="assignments"></a>

## 💻 编程作业

[`Assignments/`](Assignments/) 收录 42 个课程 OJ 练习源码，内容覆盖引用、类与对象、运算符重载、继承、多态、模板和 STL。

每个源文件开头包含：

- 📌 题目名称与 OJ 链接
- 📝 题目要求
- ⌨️ 输入说明
- 🖨️ 输出说明
- 🧠 C++ 参考实现

[🎯 进入课程 OJ](http://cxsjsxmooc.openjudge.cn/)

---

<a id="repository-structure"></a>

## 🗂️ 仓库结构

```text
.
├── Notes/
│   ├── 00目录导航.md
│   ├── 01从C到C++.md
│   ├── 02类和对象(2).md
│   ├── ...
│   └── 10C++高级主题.md
│
├── Assignments/
│   ├── 1.简单的swap.cpp
│   ├── ...
│   └── 44.编程填空：数据库内的学生信息.cpp
│
├── .vscode/
├── .gitignore
└── README.md
```

---

<a id="quick-start"></a>

## ⚡ 快速开始

### 1. 克隆仓库

```bash
git clone https://github.com/AlexZhouhr2005/C-Plus-Plus-Programming-PKU.git
cd C-Plus-Plus-Programming-PKU
```

### 2. 阅读笔记

- 🌐 **GitHub**：从 [`Notes/00目录导航.md`](Notes/00目录导航.md) 开始查看。
- 🟣 **Obsidian**：将仓库目录作为 Vault 打开。
- 🟦 **VS Code**：使用仓库内的 `.vscode` 配置编译和调试。

### 3. 编译作业

```bash
g++ -std=c++11 "Assignments/1.简单的swap.cpp" -o main
./main
```

> [!NOTE]
> 笔记的主要入口是 [`Notes/00目录导航.md`](Notes/00目录导航.md)，可以从目录跳转到任意章节与小节。

---

## 📌 说明

- 本仓库主要用于个人学习、代码练习和知识回顾。
- 笔记中的补充说明用于帮助理解课程中较难的概念。
- 编程作业的完整要求以对应 OJ 页面为准。

---

<div align="center">

### Keep learning. Keep coding.

</div>
