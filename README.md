<div align="center">

# C++ Programming Course · PKU

### 北京大学 C++ 程序设计课程学习仓库

<p>
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Course-PKU-BD0000?style=flat-square" alt="PKU">
  <img src="https://img.shields.io/badge/Notes-Obsidian-7C3AED?style=flat-square&logo=obsidian&logoColor=white" alt="Obsidian">
  <img src="https://img.shields.io/badge/Chapters-10-2F855A?style=flat-square" alt="10 Chapters">
  <img src="https://img.shields.io/badge/Assignments-42-D97706?style=flat-square" alt="42 Assignments">
</p>

我的北京大学 C++ 程序设计课程学习仓库。  
从语法基础、类与对象到继承、多态、模板与 STL。

[ 📖 笔记导航 ](Notes/00目录导航.md) · [ 💻 编程作业 ](Assignments/) · [ 🎯 课程 OJ ](http://cxsjsxmooc.openjudge.cn/)

</div>

---

## 📌 项目简介

本仓库用于记录我学习 C++ 程序设计课程的过程，主要收录：

- 📖 按课程章节整理的 C++ 学习笔记
- 💻 与知识点对应的完整代码与注释
- 🖥️ 帮助理解程序行为的重要运行结果
- 🗂️ 用于快速回顾章节内容的代码模板
- 🎯 课程 OJ 编程作业与 C++ 参考实现

## 🛠️ 仓库结构

| 目录 | 内容 | 说明 |
| --- | --- | --- |
| [`Notes/`](Notes/) | 📖 课程笔记 | 按教案顺序整理的 10 章 Obsidian 笔记 |
| [`Assignments/`](Assignments/) | 💻 编程作业 | 42 个 C++ 源码文件，包含题干、输入输出和 OJ 链接 |
| `.vscode/` | ⚙️ 编译配置 | VS Code 的构建与调试配置 |

```text
C-Plus-Plus-Programming-PKU/
├── Notes/               # 课程笔记
│   ├── 00目录导航.md
│   ├── 01从C到C++.md
│   └── 10C++高级主题.md
├── Assignments/         # OJ 编程作业
├── .vscode/             # VS Code 配置
├── .gitignore
└── README.md
```

## 📖 课程笔记

笔记以教案章节为主线，保留必要的完整代码、行尾注释和运行结果，并在章末提供可直接查阅的代码模板。

| 章节 | 主题 | 笔记 |
| :---: | --- | :---: |
| 00 | 全部章节与小节导航 | [🧭 打开目录](Notes/00目录导航.md) |
| 01 | 从 C 到 C++ | [📘 阅读](Notes/01从C到C++.md) |
| 02 | 类和对象（2） | [📘 阅读](Notes/02类和对象\(2\).md) |
| 03 | 类和对象（3） | [📘 阅读](Notes/03类和对象\(3\).md) |
| 04 | 运算符重载 | [📘 阅读](Notes/04运算重载符.md) |
| 05 | 继承与派生 | [📘 阅读](Notes/05继承与派生.md) |
| 06 | 多态 | [📘 阅读](Notes/06多态.md) |
| 07 | 输入输出、文件操作与模板 | [📘 阅读](Notes/07输入输出、文件操作与模板.md) |
| 08 | 标准模板库 STL（一） | [📘 阅读](Notes/08标准模版库STL\(一\).md) |
| 09 | 标准模板库 STL（二） | [📘 阅读](Notes/09标准模版库STL\(二\).md) |
| 10 | C++ 高级主题 | [📘 阅读](Notes/10C++高级主题.md) |

### ✨ 笔记结构

- 🧭 **章节导航**：开头列出本章全部小节，方便快速定位。
- 🧩 **概念与语法**：按教案顺序解释知识点，对课件中跳步较大的内容补充说明。
- 💻 **完整代码**：保留关键代码，注释尽量与对应代码写在同一行。
- 🖥️ **运行结果**：重要输出使用独立代码块展示。
- 🗂️ **代码模板**：章末集中展示本章核心语法与使用顺序。

## 💻 编程作业

[`Assignments/`](Assignments/) 收录了 42 个课程 OJ 练习源码。每个文件开头均包含：

- 📌 官方题目名称与 OJ 链接
- 📝 题目要求
- ⌨️ 输入说明
- 🖨️ 输出说明
- 🧠 C++ 参考实现

编译单个源文件：

```bash
g++ -std=c++11 "Assignments/1.简单的swap.cpp" -o main
./main
```

## 🚀 使用方式

### 1. 克隆仓库

```bash
git clone https://github.com/AlexZhouhr2005/C-Plus-Plus-Programming-PKU.git
cd C-Plus-Plus-Programming-PKU
```

### 2. 阅读笔记

- 🌐 **GitHub**：从 [`Notes/00目录导航.md`](Notes/00目录导航.md) 开始浏览。
- 🟣 **Obsidian**：将仓库目录作为 Vault 打开，使用内部链接跳转。
- 🟦 **VS Code**：使用仓库内的 `.vscode` 配置编译和调试 C++ 文件。

## 🛡️ 仓库说明

- 仓库中的笔记是基于课程内容整理的个人学习记录。
- 作业题目以对应 OJ 页面的说明为准。

---

<div align="center">

📘 **Keep learning. Keep coding.** 💻

</div>
