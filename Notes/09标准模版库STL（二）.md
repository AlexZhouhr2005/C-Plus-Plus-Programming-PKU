---
aliases:
  - 标准模板库 STL 二
  - C++ PKU 第九章
tags:
  - CPP
  - PKU
  - STL
  - 关联容器
  - 算法
chapter: 9
source: Lecture Slides/9.标准模板库_2.pdf
updated: 2026-07-21
---

# 09 标准模板库 STL（二）

> [!abstract] 本章内容
> 本章在顺序容器的基础上继续学习 STL，主线是：关联容器 → 容器适配器 → 通用算法 → `bitset`。学习算法时必须确认迭代器区间和排序前提。

## 本章导航

- [[#1. 关联容器|1. 关联容器]]
- [[#2. 容器适配器|2. 容器适配器]]
- [[#3. 标准模板库 STL（算法）|3. STL 算法]]
- [[#4. bitset|4. bitset]]
- [[#5. 本章小结|5. 本章小结]]
- [[#6. 代码模板|6. 代码模板]]

> [!note] 代码说明
> 教案中的独立示例已补成可编译程序，每行代码均配有同行注释。课堂选择题不收入笔记。

---

## 1. 关联容器

关联容器通过“关键字”定位元素。`set` 和 `multiset` 只保存关键字；`map` 和 `multimap` 保存“关键字—值”对应关系。

有序关联容器默认使用 `<` 建立顺序。若 `a < b` 和 `b < a` 都不成立，容器就把二者视为等价；这里判断的是排序意义上的等价，不一定是 `a == b`。

### 1.1 `pair` 模板

`pair<T1, T2>` 把两个值组合在一起，成员分别是 `first` 和 `second`。`map` 中的一个元素本质上就是一个键值对。

`pair` 按字典序比较：先比较 `first`，只有 `first` 相等时才比较 `second`。

```cpp
#include <iostream>                              // 提供 cout
#include <string>                                // 提供 string
#include <utility>                               // 提供 pair 和 make_pair
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    pair<string, int> a("Tom", 90);             // 直接构造姓名和成绩
    pair<string, int> b = make_pair("Amy", 95); // 由两个值生成 pair
    cout << a.first << ' ' << a.second << '\n';  // 访问第一个值和第二个值
    cout << boolalpha << (a < b) << '\n';        // 先按 first 比较，输出 false
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 1.2 `set` 和 `multiset`

- `set` 中的元素不能重复，插入结果是 `pair<iterator, bool>`，其中 `bool` 表示是否真的插入。
- `multiset` 允许重复元素，`count` 可以返回同一关键字的数量。
- 二者的元素都会自动排序，迭代器只能读取元素，不能直接修改关键字，否则会破坏内部顺序。

常用区间定位函数：

- `lower_bound(x)`：第一个不小于 `x` 的位置。
- `upper_bound(x)`：第一个大于 `x` 的位置。
- `equal_range(x)`：同时返回上述两个位置，范围是 `[lower_bound, upper_bound)`。

```cpp
#include <iostream>                              // 提供 cout
#include <set>                                   // 提供 set 和 multiset
#include <utility>                               // 提供 pair
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    set<int> a{3, 1, 3, 2};                      // set 自动排序并忽略重复的 3
    pair<set<int>::iterator, bool> r = a.insert(4); // 插入 4 并接收位置与状态
    cout << boolalpha << r.second << '\n';       // true 表示本次插入成功
    set<int>::iterator p = a.find(2);             // 查找值 2
    if (p != a.end()) cout << *p << '\n';        // 找到时才能解引用迭代器
    a.erase(3);                                  // 按值删除 3

    multiset<int> b{1, 2, 2, 2, 4};              // multiset 保留三个 2
    cout << b.count(2) << '\n';                  // 输出值 2 的数量
    multiset<int>::iterator first = b.lower_bound(2); // 定位第一个不小于 2 的元素
    multiset<int>::iterator last = b.upper_bound(2);  // 定位第一个大于 2 的元素
    b.erase(first, last);                        // 删除范围内所有值 2
    for (int x : b) cout << x << ' ';            // 按自动维护的升序输出
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
true
2
3
1 4
```

自定义排序规则时，把比较器类型写在第二个模板参数中。例如 `set<int, greater<int>>` 会按降序保存元素。比较器必须给出稳定、一致的严格弱序，不能让比较结果随运行过程改变。

### 1.3 `map` 和 `multimap`

- `map<Key, T>` 的关键字唯一，适合建立一对一关系。
- `multimap<Key, T>` 允许同一个关键字对应多个值，不提供 `operator[]`。
- `map` 元素类型是 `pair<const Key, T>`：关键字不能修改，值可以修改。

`m[key]` 在关键字不存在时会插入一个新元素，并对值进行默认初始化。只想查询而不想插入时，应使用 `find`；需要在不存在时直接报错时，可以使用 `at`。

```cpp
#include <iostream>                              // 提供 cout
#include <map>                                   // 提供 map 和 multimap
#include <string>                                // 提供 string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    map<string, int> score;                      // 建立姓名到成绩的映射
    score["Tom"] = 90;                          // 不存在 Tom 时先插入再赋值
    score["Amy"] = 95;                          // 插入 Amy 的成绩
    score["Tom"] += 2;                          // 找到 Tom 并修改对应值
    map<string, int>::iterator p = score.find("Bob"); // 查询 Bob 但不创建新元素
    if (p == score.end()) cout << "not found\n"; // end 表示没有找到
    cout << score.at("Tom") << '\n';            // at 返回已有关键字对应的值
    for (const pair<const string, int>& x : score) cout << x.first << ' ' << x.second << '\n'; // 遍历键值对

    multimap<string, int> book;                  // 一个作者可以对应多本书
    book.insert({"Li", 101});                   // 插入第一个同名关键字
    book.insert({"Li", 102});                   // 插入第二个同名关键字
    pair<multimap<string, int>::iterator, multimap<string, int>::iterator> r = book.equal_range("Li"); // 取得所有 Li
    for (multimap<string, int>::iterator it = r.first; it != r.second; ++it) cout << it->second << ' '; // 输出对应值
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
not found
92
Amy 95
Tom 92
101 102
```

---

## 2. 容器适配器

容器适配器不是新的底层存储结构，而是限制已有容器的操作接口。三种适配器都提供 `empty()` 和 `size()`；`pop()` 只删除元素，不返回被删除的值，因此通常先读取 `top()` 或 `front()`，再调用 `pop()`。

### 2.1 `stack`

`stack` 是后进先出结构。常用操作是 `push`、`top`、`pop`，默认底层容器是 `deque`。

### 2.2 `queue`

`queue` 是先进先出结构。使用 `front` 访问队头，使用 `back` 访问队尾，默认底层容器也是 `deque`。

### 2.3 `priority_queue`

`priority_queue` 每次让优先级最高的元素位于 `top()`。默认是大根堆；使用 `greater<T>` 可以得到小根堆。

```cpp
#include <functional>                            // 提供 greater
#include <iostream>                              // 提供 cout
#include <queue>                                 // 提供 queue 和 priority_queue
#include <stack>                                 // 提供 stack
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    stack<int> a;                                // 创建整数栈
    a.push(10);                                  // 10 入栈
    a.push(20);                                  // 20 后入栈
    cout << a.top() << '\n';                    // 输出最后进入的 20
    a.pop();                                     // 删除栈顶 20

    queue<int> b;                                // 创建整数队列
    b.push(10);                                  // 10 先入队
    b.push(20);                                  // 20 后入队
    cout << b.front() << ' ' << b.back() << '\n'; // 输出队头 10 和队尾 20
    b.pop();                                     // 删除队头 10

    priority_queue<int> c;                       // 默认创建大根堆
    c.push(3);                                   // 插入 3
    c.push(8);                                   // 插入 8
    c.push(5);                                   // 插入 5
    cout << c.top() << '\n';                    // 最大值 8 位于堆顶

    priority_queue<int, vector<int>, greater<int>> d; // 使用 greater 创建小根堆
    d.push(3);                                   // 插入 3
    d.push(8);                                   // 插入 8
    d.push(5);                                   // 插入 5
    cout << d.top() << '\n';                    // 最小值 3 位于堆顶
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
20
10 20
8
3
```

---

## 3. 标准模板库 STL（算法）

### 3.1 算法与迭代器区间

STL 算法通过迭代器访问容器，通常使用左闭右开区间 `[first, last)`：处理 `first` 指向的元素，但不处理 `last`。因此整个容器通常写成 `a.begin(), a.end()`。

算法是否可用取决于迭代器能力。例如 `sort` 需要随机访问迭代器，可用于 `vector` 和 `deque`，不能直接用于 `list`；`list` 应调用成员函数 `list::sort()`。

### 3.2 不变序列算法

不变序列算法读取元素但不改变元素。常用函数有 `find`、`find_if`、`count`、`count_if`、`min_element`、`max_element` 和 `for_each`。

```cpp
#include <algorithm>                             // 提供查找、计数和极值算法
#include <iostream>                              // 提供 cout
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

bool IsEven(int x) {                             // 定义偶数判断函数
    return x % 2 == 0;                           // 偶数返回 true
}                                                // 函数结束

int main() {                                     // 程序入口
    vector<int> a{3, 5, 2, 5, 8};                // 准备待处理序列
    vector<int>::iterator p = find(a.begin(), a.end(), 5); // 查找第一个 5
    if (p != a.end()) cout << p - a.begin() << '\n'; // 输出第一个 5 的下标
    cout << count(a.begin(), a.end(), 5) << '\n'; // 统计 5 的个数
    cout << count_if(a.begin(), a.end(), IsEven) << '\n'; // 统计偶数个数
    cout << *min_element(a.begin(), a.end()) << '\n'; // 输出最小元素
    cout << *max_element(a.begin(), a.end()) << '\n'; // 输出最大元素
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 3.3 变值算法

变值算法会修改目标区间或把结果写入另一个区间。常见函数包括 `copy`、`transform`、`replace`、`fill`、`fill_n`、`generate`、`generate_n` 和 `swap_ranges`。`fill` 写入固定值，`generate` 则反复调用函数取得新值；名称带 `_n` 的版本处理指定数量的元素。

向另一个容器写结果时，目标区间必须已有足够空间，或者使用 `back_inserter` 让容器自动追加元素。

```cpp
#include <algorithm>                             // 提供 transform、replace 和 fill
#include <iostream>                              // 提供 cout
#include <iterator>                              // 提供 back_inserter
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

int Square(int x) {                              // 定义平方函数
    return x * x;                                // 返回参数的平方
}                                                // 函数结束

int Next() {                                     // 定义连续生成整数的函数
    static int n = 0;                            // 保存上一次生成的值
    return ++n;                                  // 每次返回下一个整数
}                                                // 函数结束

int main() {                                     // 程序入口
    vector<int> a{1, 2, 3, 2};                   // 准备原序列
    vector<int> b;                               // 创建空的结果容器
    transform(a.begin(), a.end(), back_inserter(b), Square); // 计算平方并追加到 b
    replace(a.begin(), a.end(), 2, 9);           // 把 a 中所有 2 替换为 9
    fill(a.begin(), a.begin() + 2, 0);           // 把前两个元素填充为 0
    vector<int> c(4);                            // 为生成的四个值预留空间
    generate(c.begin(), c.end(), Next);          // 反复调用 Next 填满 c
    fill_n(c.begin(), 2, 7);                     // 从开头起把两个元素改为 7
    vector<int> d;                               // 创建另一个空容器
    generate_n(back_inserter(d), 3, Next);       // 生成三个值并自动追加到 d
    swap_ranges(a.begin(), a.end(), c.begin());  // 交换 a 与 c 的全部元素
    for (int x : a) cout << x << ' ';            // 输出修改后的 a
    cout << '\n';                               // 当前行结束
    for (int x : b) cout << x << ' ';            // 输出平方序列 b
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 3.4 删除算法

`remove` 和 `remove_if` 不会改变容器大小。它们只把保留元素移到区间前部，并返回“新的逻辑末尾”。真正缩短 `vector`、`deque` 或 `string` 时，要使用 **erase-remove**：

```cpp
#include <algorithm>                             // 提供 remove、remove_if 和 unique
#include <iostream>                              // 提供 cout
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

bool IsOdd(int x) {                              // 定义奇数判断函数
    return x % 2 != 0;                           // 奇数返回 true
}                                                // 函数结束

int main() {                                     // 程序入口
    vector<int> a{1, 2, 2, 3, 4, 4};             // 准备含重复值的序列
    vector<int>::iterator p = remove(a.begin(), a.end(), 2); // 把值 2 移到逻辑区间之外
    cout << a.size() << '\n';                    // remove 后物理大小仍是 6
    a.erase(p, a.end());                         // 删除逻辑末尾之后的无效元素
    a.erase(remove_if(a.begin(), a.end(), IsOdd), a.end()); // 删除所有奇数
    sort(a.begin(), a.end());                    // unique 前先排序以聚集相同值
    a.erase(unique(a.begin(), a.end()), a.end()); // 删除连续重复项并缩短容器
    for (int x : a) cout << x << ' ';            // 输出最终序列
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

输出：

```text
6
4
```

`unique` 也只处理相邻重复元素。因此要删除所有重复值，通常先排序，再执行 `erase(unique(...), end())`。

### 3.5 变序算法

变序算法改变元素顺序，不改变元素值。常用函数包括 `reverse`、`rotate`、`next_permutation` 和 `shuffle`。旧课件中的 `random_shuffle` 已从 C++17 删除，现代代码应使用带随机数引擎的 `shuffle`。

`next_permutation` 把序列变成下一个字典序排列；若已是最后一个排列，则变回第一个排列并返回 `false`。要枚举全部排列，应先把序列升序排列。

```cpp
#include <algorithm>                             // 提供 reverse、rotate 和 next_permutation
#include <iostream>                              // 提供 cout
#include <random>                                // 提供 mt19937 随机数引擎
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    vector<int> a{1, 2, 3, 4};                   // 准备待变序序列
    reverse(a.begin(), a.end());                 // 整体逆序为 4 3 2 1
    rotate(a.begin(), a.begin() + 1, a.end());   // 把首元素移到区间末尾
    mt19937 rng(1);                              // 用固定种子创建可复现的随机数引擎
    shuffle(a.begin(), a.end(), rng);            // 随机打乱整个序列
    for (int x : a) cout << x << ' ';            // 输出变序结果
    cout << '\n';                               // 当前行结束

    vector<int> b{1, 2, 3};                      // 准备升序排列
    do {                                         // 至少输出当前排列一次
        for (int x : b) cout << x;               // 输出一个排列
        cout << '\n';                           // 当前排列结束
    } while (next_permutation(b.begin(), b.end())); // 生成并判断下一个排列
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 3.6 排序算法

- `sort`：对整个区间排序，不保证相等元素的原相对顺序。
- `stable_sort`：稳定排序，等价元素保持原相对顺序。
- `partial_sort`：只保证前一部分是整个区间中最小的若干元素，并按序排列。
- `nth_element`：把第 `n` 个位置放上排序后应在该位置的元素；两侧只保证大小关系，不保证各自有序。

```cpp
#include <algorithm>                             // 提供排序算法
#include <iostream>                              // 提供 cout
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

bool Desc(int a, int b) {                        // 定义降序比较函数
    return a > b;                                // a 应在 b 前面时返回 true
}                                                // 函数结束

int main() {                                     // 程序入口
    vector<int> a{6, 2, 8, 1, 5};                // 准备待排序序列
    sort(a.begin(), a.end(), Desc);              // 按自定义规则降序排序
    for (int x : a) cout << x << ' ';            // 输出 8 6 5 2 1
    cout << '\n';                               // 当前行结束

    vector<int> b{6, 2, 8, 1, 5};                // 重新准备无序序列
    nth_element(b.begin(), b.begin() + 2, b.end()); // 让下标 2 放置升序后的第三个元素
    cout << b[2] << '\n';                       // 输出中间位置的值 5
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

比较函数应表达“前一个参数是否应排在后一个参数之前”。升序写 `a < b`，降序写 `a > b`；不要写 `a <= b` 或 `a >= b`。

### 3.7 堆算法

堆只保证首元素是极值，不保证整体有序。默认比较规则下建立的是大根堆。

- `make_heap`：把普通区间调整成堆。
- `push_heap`：先在末尾加入元素，再把它并入堆。
- `pop_heap`：把堆顶换到末尾，再由容器删除末尾元素。
- `sort_heap`：把堆转换为有序区间，转换后不再保持堆结构。

```cpp
#include <algorithm>                             // 提供堆算法
#include <iostream>                              // 提供 cout
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    vector<int> a{3, 1, 8, 5};                   // 准备普通序列
    make_heap(a.begin(), a.end());               // 建立大根堆
    a.push_back(9);                              // 先把新元素放到末尾
    push_heap(a.begin(), a.end());               // 把末尾元素并入堆
    cout << a.front() << '\n';                  // 输出当前最大值 9
    pop_heap(a.begin(), a.end());                // 把最大值移动到末尾
    cout << a.back() << '\n';                   // 读取被移出的最大值
    a.pop_back();                                // 真正从容器删除末尾元素
    sort_heap(a.begin(), a.end());               // 把剩余堆转换成升序序列
    for (int x : a) cout << x << ' ';            // 输出排序结果
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 3.8 有序区间算法

`binary_search`、`lower_bound`、`upper_bound` 和 `equal_range` 的输入必须已经按相同规则排序。

- `binary_search` 只回答是否存在，不给出位置。
- `lower_bound` 返回第一个不小于目标值的位置。
- `upper_bound` 返回第一个大于目标值的位置。
- `equal_range` 返回所有等价元素所在的左闭右开区间。

集合算法 `set_union`、`set_intersection`、`set_difference` 和 `set_symmetric_difference` 也要求两个输入区间有序，结果区间要预留空间或使用插入迭代器。

```cpp
#include <algorithm>                             // 提供二分和集合算法
#include <iostream>                              // 提供 cout
#include <iterator>                              // 提供 back_inserter
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    vector<int> a{1, 2, 2, 4, 7};                // 准备升序区间
    cout << boolalpha << binary_search(a.begin(), a.end(), 4) << '\n'; // 判断 4 是否存在
    vector<int>::iterator first = lower_bound(a.begin(), a.end(), 2); // 找到第一个 2
    vector<int>::iterator last = upper_bound(a.begin(), a.end(), 2);  // 找到最后一个 2 之后
    cout << last - first << '\n';                // 输出 2 的数量

    vector<int> b{2, 3, 7};                      // 准备第二个升序区间
    vector<int> c;                               // 保存并集结果
    set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(c)); // 计算两个有序区间的并集
    for (int x : c) cout << x << ' ';            // 输出并集
    cout << '\n';                               // 当前行结束
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

### 3.9 数值算法

数值算法位于 `<numeric>`。常用函数有 `accumulate`、`inner_product`、`partial_sum` 和 `adjacent_difference`。

`accumulate` 的返回类型由初始值决定。求浮点数之和时，初始值应写成 `0.0`，不能写 `0`。

```cpp
#include <iostream>                              // 提供 cout
#include <numeric>                               // 提供数值算法
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    vector<int> a{1, 2, 3, 4};                   // 准备数值序列
    cout << accumulate(a.begin(), a.end(), 0) << '\n'; // 从整数 0 开始累加
    vector<int> b(a.size());                     // 为部分和预留相同大小的空间
    partial_sum(a.begin(), a.end(), b.begin());  // 计算 1 3 6 10
    for (int x : b) cout << x << ' ';            // 输出部分和
    cout << '\n';                               // 当前行结束
    cout << inner_product(a.begin(), a.end(), a.begin(), 0) << '\n'; // 计算平方和
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

---

## 4. `bitset`

`bitset<N>` 保存固定为 `N` 位的二进制序列，长度必须在编译时确定。常用操作有：

- `set`、`reset`、`flip`：置 1、置 0、取反。
- `test(i)` 或 `operator[]`：读取第 `i` 位。
- `count`、`any`、`none`、`all`：统计和判断位状态。
- `to_ulong`、`to_ullong`、`to_string`：转换为整数或字符串。
- `&`、`|`、`^`、`~`、`<<`、`>>`：位运算。

下标 `0` 表示最低位，也就是输出二进制字符串的最右一位。

```cpp
#include <bitset>                                // 提供 bitset
#include <iostream>                              // 提供 cout
#include <string>                                // 提供 string
using namespace std;                             // 使用标准命名空间

int main() {                                     // 程序入口
    bitset<8> a(10);                             // 用十进制 10 初始化为 00001010
    bitset<8> b(string("00001100"));             // 用二进制字符串初始化
    a.set(0);                                    // 把最低位置为 1
    a.reset(1);                                  // 把第 1 位清零
    a.flip(2);                                   // 把第 2 位取反
    cout << a << ' ' << a.count() << '\n';      // 输出位串和 1 的数量
    cout << boolalpha << a.test(3) << '\n';     // 检查第 3 位
    cout << (a & b) << '\n';                    // 输出按位与结果
    cout << (a | b) << '\n';                    // 输出按位或结果
    cout << a.to_ulong() << '\n';               // 转换为 unsigned long
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```

---

## 5. 本章小结

1. 需要元素自动有序：选 `set`、`multiset`、`map` 或 `multimap`。
2. 需要后进先出、先进先出或快速取极值：选 `stack`、`queue` 或 `priority_queue`。
3. 处理容器内容：把容器表示成 `[begin, end)`，再选择查找、变值、删除、变序或排序算法。
4. 调用有序区间算法：先确认区间已按同一个比较规则排序。
5. 删除顺序容器中的元素：牢记算法 `remove` 之后还要调用容器的 `erase`。

---

## 6. 代码模板

使用顺序：**读取数据 → 排序与去重 → 建立映射 → 使用优先队列 → 二分查找 → 位状态处理**。

```cpp
#include <algorithm>                             // 提供 sort、unique、remove 和 binary_search
#include <bitset>                                // 提供 bitset
#include <functional>                            // 提供 greater
#include <iostream>                              // 提供 cin 和 cout
#include <map>                                   // 提供 map
#include <queue>                                 // 提供 priority_queue
#include <set>                                   // 提供 set
#include <vector>                                // 提供 vector
using namespace std;                             // 使用标准命名空间

// 1. 读取数据
int main() {                                     // 程序入口
    int n;                                       // 保存数据个数
    cin >> n;                                    // 读取数据个数
    vector<int> a(n);                            // 按数据个数创建 vector
    for (int& x : a) cin >> x;                   // 依次读取每个整数

    // 2. 排序、删除指定值和去重
    sort(a.begin(), a.end());                    // 升序排列全部元素
    a.erase(remove(a.begin(), a.end(), 0), a.end()); // 删除所有值 0
    a.erase(unique(a.begin(), a.end()), a.end()); // 删除排序后的重复值
    for (int x : a) cout << x << ' ';            // 输出整理后的序列
    cout << '\n';                               // 当前行结束

    // 3. set 和 map
    set<int> s(a.begin(), a.end());              // 用区间建立自动有序的集合
    map<int, int> cnt;                           // 建立“数值到出现次数”的映射
    for (int x : a) ++cnt[x];                    // 统计每个值出现的次数
    if (s.find(5) != s.end()) cout << "has 5\n"; // 使用 find 判断集合中是否有 5
    if (cnt.find(5) != cnt.end()) cout << cnt.at(5) << '\n'; // 不额外插入地查询 5

    // 4. priority_queue
    priority_queue<int> q;                       // 创建默认大根堆
    for (int x : a) q.push(x);                   // 把所有元素加入优先队列
    if (!q.empty()) cout << q.top() << '\n';    // 非空时输出最大值

    // 5. 有序区间查找
    bool ok = binary_search(a.begin(), a.end(), 5); // 在升序区间中二分查找 5
    vector<int>::iterator p = lower_bound(a.begin(), a.end(), 5); // 找到第一个不小于 5 的位置
    cout << boolalpha << ok << ' ' << p - a.begin() << '\n'; // 输出存在状态和插入位置

    // 6. bitset 状态
    bitset<8> state;                             // 创建八位状态集合
    state.set(1);                                // 把第 1 个状态置为有效
    state.set(3);                                // 把第 3 个状态置为有效
    state.flip(1);                               // 把第 1 个状态取反
    cout << state << ' ' << state.count() << '\n'; // 输出全部状态和有效状态数
    return 0;                                    // 正常结束程序
}                                                // main 函数结束
```
