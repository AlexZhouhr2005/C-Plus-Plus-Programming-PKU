/*
 * 题目：List
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/7/
 *
 * 题目要求：
 * 维护多个编号小于 10000 的整数序列，支持 new、add、merge、unique 和 out 命令。merge 将两个不同编号的序列合并并清空第二个；out
 * 按升序输出。
 *
 * 输入：
 * 第一行是命令数 n，随后 n 行各为一条命令，n 不超过 200000。
 *
 * 输出：
 * 遇到 out 命令时，按升序输出对应序列中的元素，以空格分隔。
 */

#include <iostream>
#include <set>      // 使用 multiset 存储序列，自动排序且允许重复
#include <vector>   // 使用 vector 存储多个序列，id 作为索引
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;                       // 命令总数
    vector<multiset<int> > seq(10000); // 由于 id < 10000，创建 10000 个 multiset，每个 id 对应一个序列

    string cmd;                     // 命令字符串
    int id, id2, num;               // 命令参数

    while (n--) {                    // 循环处理每条命令
        cin >> cmd;                  // 读取命令类型

        if (cmd == "new") {          // 新建序列：清空对应 id 的 multiset
            cin >> id;
            seq[id].clear();          // 确保该序列为空
        }
        else if (cmd == "add") {     // 添加整数到指定序列
            cin >> id >> num;
            seq[id].insert(num);      // multiset 自动排序
        }
        else if (cmd == "merge") {   // 归并两个序列
            cin >> id >> id2;
            if (id != id2) {           // 只有 id 不同时才操作
                // 将 id2 中的所有元素插入到 id 的 multiset 中
                seq[id].insert(seq[id2].begin(), seq[id2].end());
                seq[id2].clear();       // 清空 id2 的序列
            }
        }
        else if (cmd == "unique") {  // 去除序列中的重复元素
            cin >> id;
            multiset<int>& s = seq[id]; // 引用当前序列，简化书写
            if (!s.empty()) {
                // 由于 multiset 已排序，重复元素相邻
                multiset<int>::iterator prev = s.begin();   // 指向第一个元素
                multiset<int>::iterator it = prev;
                ++it;                                        // 指向第二个元素
                while (it != s.end()) {
                    if (*it == *prev) {   // 发现重复
                        it = s.erase(it);   // 删除当前元素，返回指向下一个的迭代器
                    } else {
                        // 没有重复，两个迭代器同时前进
                        prev = it;
                        ++it;
                    }
                }
            }
        }
        else if (cmd == "out") {     // 输出指定序列的所有元素（从小到大）
            cin >> id;
            for (multiset<int>::iterator it = seq[id].begin(); it != seq[id].end(); ++it) {
                cout << *it << ' ';
            }
            cout << endl;               // 输出换行
        }
    }

    return 0;
}
