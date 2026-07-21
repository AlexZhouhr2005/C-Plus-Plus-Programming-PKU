/*
 * 题目：Set
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw9/1/
 *
 * 题目要求：
 * 维护一个允许重复整数的集合，支持 add x、del x、ask x；同时记录某个值历史上是否曾被加入。
 *
 * 输入：
 * 第一行是命令数 n，随后 n 行为操作，n 不超过 100000。
 *
 * 输出：
 * add 输出操作后的 x 数量；del 输出删除前数量；ask 输出是否曾加入过以及当前数量。
 */

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    unordered_map<int, int> cnt;   // 当前集合中每个数的个数
    unordered_set<int> ever;       // 记录历史上是否出现过某个数
    string op;
    int x;

    while (n--) {
        cin >> op >> x;

        if (op == "add") {
            cnt[x]++;               // 个数加1
            ever.insert(x);         // 标记为曾加入
            cout << cnt[x] << endl;
        }
        else if (op == "del") {
            cout << cnt[x] << endl; // 输出操作前的个数
            cnt[x] = 0;             // 删除所有等于 x 的元素
        }
        else if (op == "ask") {
            int e = ever.count(x) ? 1 : 0;  // 是否曾加入
            cout << e << " " << cnt[x] << endl;
        }
    }
    return 0;
}
