---
aliases:
  - string 类
  - 标准模板库 STL 一
  - C++ PKU 第八章
tags:
  - CPP
  - PKU
  - string
  - STL
  - 容器
chapter: 8
source:
  - Lecture Slides/8.1string类.pdf
  - Lecture Slides/8.2标准模板库_1.pdf
updated: 2026-07-21
---

# 08 `string` 类与标准模板库 STL（一）

> [!abstract] 本章内容
> 本章先完整整理 `string` 的构造、连接、比较、查找和修改，再进入 STL 的三个核心部分：容器保存数据、迭代器标记区间、算法处理区间。最后重点介绍 `vector`、`deque`、`list` 和函数对象。

## 本章导航

- [[#1. string 类|1. string 类]]
- [[#2. 字符串流处理|2. 字符串流处理]]
- [[#3. STL 基本概念|3. STL 基本概念]]
- [[#4. 容器概述|4. 容器概述]]
- [[#5. 迭代器|5. 迭代器]]
- [[#6. vector、deque 和 list|6. 顺序容器]]
- [[#7. STL 中“大”“小”和“相等”的概念|7. 比较规则]]
- [[#8. 函数对象|8. 函数对象]]
- [[#9. 本章小结|9. 本章小结]]
- [[#10. 代码模板|10. 代码模板]]

> [!note] 代码说明
> 两份教案中的独立示例已补成可编译程序，每行代码均配有同行注释。课堂选择题不收入笔记。

---

## 1. `string` 类

`std::string` 是 `std::basic_string<char>` 的别名。使用它需要包含 `<string>`。

### 1.1 初始化、长度与输入

```cpp
#include <iostream>                              // 提供标准输入输出
#include <string>                                // 提供 std::string 和 std::getline
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    string s1("Hello");                         // 用 C 风格字符串构造
    string s2(8, 'x');                           // 构造八个字符 x
    string month = "March";                     // 使用字符串字面量初始化
    string s3;                                   // 默认构造空字符串
    s3 = 'n';                                    // string 对象可以接收单个字符赋值
    cout << s1 << ' ' << s2 << ' ' << month << ' ' << s3 << '\n'; // 输出四个字符串
    cout << s1.length() << ' ' << s1.size() << '\n'; // length 和 size 都返回字符数
    string word;                                 // 准备读取一个不含空格的字段
    string line;                                 // 准备读取完整一行
    cin >> word;                                 // 遇到空白字符停止
    getline(cin >> ws, line);                    // ws 先跳过前导空白，再读取完整一行
    cout << word << '|' << line << '\n';         // 输出两种读取结果
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

`string s = 'c'` 不能用于初始化，因为单个字符不是字符串；但对象创建后可以执行 `s = 'c'`。要构造多个相同字符，使用 `string(count, ch)`。

### 1.2 赋值、字符访问和连接

- `s2 = s1`、`s2.assign(s1)`：复制整个字符串。
- `s2.assign(s1, pos, count)`：复制子区间。
- `s[i]`：不检查范围。
- `s.at(i)`：越界时抛出 `std::out_of_range`。
- `s1 += s2`、`s1 + s2`、`s1.append(s2)`：连接字符串。

### 1.3 比较、子串与交换

- `==`、`!=`、`<`、`<=`、`>`、`>=` 按字典序比较。
- `compare` 返回负数、零或正数，不应依赖它必须返回 `-1` 或 `1`。
- `substr(pos, count)` 返回子串；字符不足时复制到末尾。
- `swap` 交换两个字符串内容。

```cpp
#include <iostream>                              // 提供 std::cout
#include <string>                                // 提供 std::string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    string s1("catpig");                        // 准备源字符串
    string s2;                                   // 准备目标字符串
    s2.assign(s1, 1, 3);                         // 从下标 1 开始复制 3 个字符，得到 atp
    cout << s2 << '\n';                          // 输出 atp
    string a("good ");                          // 准备第一段文本
    string b("morning!");                       // 准备第二段文本
    a += b;                                      // 使用 += 连接字符串
    a.append(" PKU");                           // 使用 append 继续追加
    cout << a << '\n';                           // 输出连接后的字符串
    string x("hello");                          // 准备比较字符串
    string y("hell");                           // 准备较短字符串
    cout << (x > y) << ' ' << x.compare(y) << '\n'; // 输出关系比较和 compare 结果符号
    cout << string("hello world").substr(4, 5) << '\n'; // 从下标 4 取 5 个字符，输出 o wor
    x.swap(y);                                   // 交换 x 和 y 的内容
    cout << x << ' ' << y << '\n';               // 输出 hell hello
    cout << y[1] << ' ' << y.at(1) << '\n';      // 两种方式都读取下标 1 的字符
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 1.4 寻找 `string` 中的字符

所有查找函数找不到时都返回 `string::npos`，判断时必须与 `string::npos` 比较，不能依赖其具体数字。

- `find(text, pos)`：从 `pos` 开始向后找完整子串。
- `rfind(text, pos)`：从后向前找完整子串。
- `find_first_of(chars)`：找第一个属于字符集合的位置。
- `find_last_of(chars)`：找最后一个属于字符集合的位置。
- `find_first_not_of(chars)`：找第一个不属于字符集合的位置。
- `find_last_not_of(chars)`：找最后一个不属于字符集合的位置。

```cpp
#include <iostream>                              // 提供 std::cout
#include <string>                                // 提供 std::string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    string s("hello worlld");                   // 准备含有两个 ll 的字符串
    size_t p1 = s.find("ll");                   // 从前向后找第一个 ll
    size_t p2 = s.find("ll", 3);                // 从下标 3 开始找下一个 ll
    size_t p3 = s.rfind("ll");                  // 从后向前找 ll
    size_t p4 = s.find_first_of("abcde");       // 找第一个属于集合的字符
    size_t p5 = s.find_last_not_of("abcde");    // 找最后一个不属于集合的字符
    cout << p1 << ' ' << p2 << ' ' << p3 << '\n'; // 输出 2 9 9
    cout << p4 << ' ' << p5 << '\n';             // 输出对应位置
    if (s.find("xyz") == string::npos) cout << "not found\n"; // 正确判断查找失败
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
2 9 9
1 10
not found
```

### 1.5 删除、替换与插入

```cpp
#include <iostream>                              // 提供 std::cout
#include <string>                                // 提供 std::string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    string s("hello worlld");                   // 准备待修改字符串
    s.erase(5);                                  // 删除下标 5 及其后的全部字符
    cout << s << '\n';                           // 输出 hello
    s = "hello world";                          // 恢复示例字符串
    s.replace(2, 3, "haha");                    // 把下标 2 开始的 3 个字符换成 haha
    cout << s << '\n';                           // 输出 hehaha world
    s = "hello world";                          // 再次恢复示例字符串
    s.replace(2, 3, "haha", 1, 2);             // 使用 haha 中下标 1 开始的 2 个字符替换
    cout << s << '\n';                           // 输出 heah world
    string t("show insert");                    // 准备插入内容
    s = "hello world";                          // 恢复目标字符串
    s.insert(5, t);                              // 在下标 5 前插入整个 t
    cout << s << '\n';                           // 输出 helloshow insert world
    s.insert(2, t, 5, 3);                       // 把 t 的下标 5 开始 3 个字符插到下标 2
    cout << s << '\n';                           // 输出再次插入后的字符串
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
hello
hehaha world
heah world
helloshow insert world
heinslloshow insert world
```

### 1.6 C 风格字符串与 `copy`

- `c_str()` 返回以 `\0` 结尾的 `const char*`，适合传给只接受 C 字符串的接口。
- `data()` 返回连续字符存储的地址；修改字符串可能使此前取得的地址失效。
- `copy(buf, count, pos)` 复制字符但不会自动添加结尾 `\0`，需要自己补上。

```cpp
#include <cstdio>                                // 提供 std::printf
#include <iostream>                              // 提供 std::cout
#include <string>                                // 提供 std::string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    string s("hello world");                    // 准备字符串对象
    std::printf("%s\n", s.c_str());             // 把只读 C 字符串交给 printf
    const char* p = s.data();                    // 取得连续字符数据地址
    cout.write(p, static_cast<streamsize>(s.size())); // 按已知长度输出全部字符
    cout << '\n';                               // 当前行结束
    char buf[6]{};                               // 准备能容纳五个字符和结尾零的数组
    size_t n = s.copy(buf, 5, 0);                // 从下标 0 最多复制五个字符
    buf[n] = '\0';                              // copy 不补零，需要手动终止字符串
    cout << buf << '\n';                         // 输出 hello
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

---

## 2. 字符串流处理

`istringstream` 从字符串中按流规则读取，`ostringstream` 把多种数据格式化到字符串中，适合解析一行输入和拼接格式化结果。

```cpp
#include <iostream>                              // 提供 std::cout
#include <sstream>                               // 提供字符串流
#include <string>                                // 提供 std::string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    string input("Input test 123 4.7 A");       // 准备待解析字符串
    istringstream in(input);                     // 创建字符串输入流
    string a;                                    // 接收第一个单词
    string b;                                    // 接收第二个单词
    int i;                                       // 接收整数
    double d;                                    // 接收浮点数
    char c;                                      // 接收字符
    in >> a >> b >> i >> d >> c;                 // 按空白依次解析五个字段
    cout << a << ' ' << b << ' ' << i << ' ' << d << ' ' << c << '\n'; // 输出解析结果
    long extra;                                  // 准备读取不存在的额外字段
    if (!(in >> extra)) cout << "empty\n";       // 读取失败时输出 empty
    ostringstream out;                           // 创建字符串输出流
    out << "This " << 10 << " ok";             // 把文字和整数写入内存流
    cout << out.str() << '\n';                   // 取得最终字符串并输出
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
Input test 123 4.7 A
empty
This 10 ok
```

---

## 3. STL 基本概念

标准模板库把常用数据结构和算法写成模板，核心由三部分组成：

- 容器：保存一组对象的类模板。
- 迭代器：指向容器元素并描述区间的位置对象，使用方式类似指针。
- 算法：通过迭代器区间操作元素的函数模板。

STL 通常使用半开区间 `[first, last)`：包含 `first`，不包含 `last`。空区间满足 `first == last`。

把对象插入容器时通常保存的是对象副本；容器和算法若需要排序或查找，就需要元素支持相应的 `==`、`<` 或自定义比较器。

---

## 4. 容器概述

### 4.1 顺序容器

- `vector`：连续存储，随机访问快，尾部增删高效；中间插入删除需要移动元素。
- `deque`：分段连续，支持随机访问，两端增删高效。
- `list`：双向链表，不支持随机下标；已知位置插入删除高效。

### 4.2 关联容器

`set`、`multiset`、`map`、`multimap` 按关键字有序存储，第 9 章详细整理。

### 4.3 容器适配器

`stack`、`queue`、`priority_queue` 限制底层容器接口，不直接提供迭代器，第 9 章详细整理。

---

## 5. 迭代器

### 5.1 定义和访问

```text
容器类型::iterator          // 可修改元素
容器类型::const_iterator    // 只能读取元素
容器类型::reverse_iterator  // 反向遍历
```

`begin()` 指向第一个元素，`end()` 指向最后一个元素之后；不能解引用 `end()`。

### 5.2 双向迭代器与随机访问迭代器

- 双向迭代器：支持 `++`、`--`、`*`、`->`、`==`、`!=`。
- 随机访问迭代器：额外支持 `+n`、`-n`、迭代器相减、`<`、`[]`。
- `vector`、`deque` 使用随机访问迭代器；`list` 和有序关联容器使用双向迭代器。

```cpp
#include <algorithm>                             // 提供 std::find
#include <iostream>                              // 提供 std::cout
#include <vector>                                // 提供 std::vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    vector<int> v = {1, 2, 3, 4};               // 创建顺序容器
    for (vector<int>::iterator it = v.begin(); it != v.end(); ++it) { // 使用普通迭代器遍历
        *it *= 2;                                // 普通迭代器可以修改元素
    }                                            // 修改循环结束
    for (vector<int>::const_iterator it = v.cbegin(); it != v.cend(); ++it) { // 使用常量迭代器
        cout << *it << ' ';                      // 常量迭代器只能读取元素
    }                                            // 读取循环结束
    cout << '\n';                               // 当前行结束
    vector<int>::iterator p = find(v.begin(), v.end(), 6); // 在半开区间中查找 6
    if (p != v.end()) cout << (p - v.begin()) << '\n'; // 随机访问迭代器相减得到下标 2
    int a[4] = {10, 20, 30, 40};                // 普通数组也能作为算法区间
    int* q = find(a, a + 4, 20);                // 指针本身就是数组迭代器
    if (q != a + 4) cout << *q << '\n';          // 找到时输出 20
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
2 4 6 8
2
20
```

### 5.3 迭代器失效

- `vector` 扩容后原有迭代器、指针和引用全部失效；中间插入删除还会使操作位置及其后的迭代器失效。
- `list` 插入通常不影响其他迭代器，删除只使被删元素的迭代器失效。
- 修改容器结构后，不要继续使用未确认仍有效的旧迭代器。

---

## 6. `vector`、`deque` 和 `list`

### 6.1 `vector` 与 `deque`

`vector` 和 `deque` 都支持 `[]`、`at`、`front`、`back`、`push_back`、`pop_back`、`insert`、`erase`。`deque` 还高效支持 `push_front` 和 `pop_front`。

### 6.2 `list` 容器

`list` 除通用成员外，还提供适合链表结构的 `sort`、`remove`、`unique`、`merge`、`reverse` 和 `splice`。`std::sort` 要求随机访问迭代器，所以不能用于 `list`，应调用 `list::sort()`。

```cpp
#include <deque>                                 // 提供 std::deque
#include <iostream>                              // 提供 std::cout
#include <list>                                  // 提供 std::list
#include <vector>                                // 提供 std::vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    vector<int> v = {1, 2, 3};                  // 创建连续存储的动态数组
    v.push_back(4);                              // 在 vector 尾部加入 4
    cout << v[2] << '\n';                        // 随机访问下标 2，输出 3
    deque<int> d = {2, 3};                      // 创建双端队列
    d.push_front(1);                             // 在 deque 头部加入 1
    d.push_back(4);                              // 在 deque 尾部加入 4
    cout << d.front() << ' ' << d.back() << '\n'; // 输出两端元素 1 4
    list<int> a = {3, 1, 2, 2};                 // 创建双向链表
    a.sort();                                    // 使用 list 自己的排序函数
    a.unique();                                  // 删除相邻重复元素，得到 1 2 3
    a.remove(2);                                 // 删除所有值为 2 的元素
    list<int> b = {4, 5};                       // 创建第二条有序链表
    a.merge(b);                                  // 合并两个有序链表，b 变为空
    a.reverse();                                 // 反转链表元素顺序
    for (int x : a) cout << x << ' ';            // 输出反转后的元素
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

---

## 7. STL 中“大”“小”和“相等”的概念

不同算法可能使用不同判定：

- `find` 默认使用 `==` 判断相等。
- `sort`、有序容器和有序区间算法默认使用 `<` 建立顺序。
- 在基于 `<` 的结构中，若 `!(a < b) && !(b < a)`，二者被视为等价；不一定调用 `==`。
- 自定义比较器必须形成严格弱序，不能写成 `a <= b`。

这解释了为什么同一类型若重载的 `==` 与 `<` 逻辑不一致，不同算法可能得到不同的“相等”结果。

---

## 8. 函数对象

定义了 `operator()` 的对象可以像函数一样调用，称为函数对象。与普通函数指针相比，函数对象还能携带状态，并且其类型可供模板推导和内联优化。

```cpp
#include <algorithm>                             // 提供 std::for_each 和 std::sort
#include <functional>                            // 提供 std::greater
#include <iostream>                              // 提供 std::cout
#include <vector>                                // 提供 std::vector
using namespace std;                             // 使用标准命名空间

class Average {                                  // 定义带状态的函数对象
private:                                         // 以下成员只能在类内直接访问
    double sum;                                  // 保存累计和
    int count;                                   // 保存累计个数
public:                                          // 以下成员可在类外调用
    Average() : sum(0), count(0) {}              // 初始化统计状态
    void operator()(int x) { sum += x; count++; } // 每次调用时累计一个元素
    double value() const { return count ? sum / count : 0; } // 返回平均值
};                                               // Average 类定义结束

int main() {                                     // 程序入口
    vector<int> v = {3, 1, 4, 2};               // 创建待处理数组
    Average result = for_each(v.begin(), v.end(), Average()); // 算法返回处理后的函数对象
    cout << result.value() << '\n';              // 输出平均值 2.5
    sort(v.begin(), v.end(), greater<int>());    // 使用标准函数对象按降序排序
    for (int x : v) cout << x << ' ';            // 输出 4 3 2 1
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

---

## 9. 本章小结

1. `string` 的查找失败统一用 `string::npos` 判断，`copy` 不会自动补 `\0`。
2. 字符串流适合把整行文本解析成字段，或把多个值拼成字符串。
3. STL 使用容器存数据、迭代器表示 `[first,last)` 区间、算法处理区间。
4. `vector` 适合随机访问，`deque` 适合两端操作，`list` 适合已知位置的插入删除。
5. 算法和容器可能使用 `==`、`<` 或自定义函数对象，比较器必须保持一致且满足严格弱序。

---

## 10. 代码模板

使用顺序：读取整行 → 用字符串流拆字段 → 存入容器 → 用迭代器和算法处理 → 输出结果。

```cpp
#include <algorithm>                             // 提供排序和查找算法
#include <functional>                            // 提供 std::greater
#include <iostream>                              // 提供标准输入输出
#include <list>                                  // 提供 std::list
#include <sstream>                               // 提供字符串流
#include <string>                                // 提供 std::string
#include <vector>                                // 提供 std::vector
using namespace std;                             // 使用标准命名空间

// 1. 读取并拆分一行整数
int main() {                                     // 程序入口
    string line;                                 // 保存完整输入行
    getline(cin, line);                          // 读取包含空格的一整行
    istringstream in(line);                      // 把这一行变成输入流
    vector<int> a;                               // 保存解析出的整数
    int x;                                       // 保存每次解析的整数
    while (in >> x) a.push_back(x);              // 读取成功时加入 vector

    // 2. vector、迭代器和算法
    sort(a.begin(), a.end());                    // 默认按从小到大排序
    vector<int>::iterator p = find(a.begin(), a.end(), 5); // 查找值 5
    if (p != a.end()) cout << "index=" << p - a.begin() << '\n'; // 找到时输出下标
    for (vector<int>::const_iterator it = a.cbegin(); it != a.cend(); ++it) cout << *it << ' '; // 只读遍历
    cout << '\n';                               // 当前行结束

    // 3. list 特有操作
    list<int> b(a.begin(), a.end());             // 用 vector 区间创建 list
    b.unique();                                  // 已排序时删除相邻重复元素
    b.remove(0);                                 // 删除所有值为 0 的元素
    b.sort(greater<int>());                      // 使用函数对象按降序排序
    for (int v : b) cout << v << ' ';            // 输出 list 元素
    cout << '\n';                               // 当前行结束

    // 4. string 常用操作
    string s = "hello world";                   // 准备字符串
    size_t pos = s.find("world");               // 查找子串起点
    if (pos != string::npos) s.replace(pos, 5, "PKU"); // 找到后替换五个字符
    cout << s.substr(0, 9) << '\n';              // 输出替换后的子串
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```
