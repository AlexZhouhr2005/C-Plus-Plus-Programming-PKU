/*
 * 题目：热血格斗场
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw9/2/
 *
 * 题目要求：
 * 按注册顺序恢复格斗场比赛。每位新会员选择实力差绝对值最小的已有会员；若差值相同，选择实力较弱者。初始会员 id=1、实力值=1000000000。
 *
 * 输入：
 * 第一行是新会员数 n，随后 n 行按注册顺序给出 id 和互不相同的实力值。
 *
 * 输出：
 * 每位新会员输出一行：新会员 id 和其对手 id。
 */

#include <iostream>
#include <map>
#include <cmath>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<int, int> mp; // 实力 -> id
    mp[1000000000] = 1; // 初始会员

    while (n--) {
        int id, power;
        cin >> id >> power;

        auto it = mp.lower_bound(power); // 第一个 >= power 的
        int opp_id;
        if (it == mp.begin()) {
            // 没有比power小的，只能选第一个
            opp_id = it->second;
        } else if (it == mp.end()) {
            // 所有都小于power，选最后一个
            opp_id = prev(it)->second;
        } else {
            // 两边都有，比较差值
            int diff1 = abs(it->first - power);
            int diff2 = abs(prev(it)->first - power);
            if (diff1 < diff2) {
                opp_id = it->second;
            } else if (diff1 > diff2) {
                opp_id = prev(it)->second;
            } else {
                // 差值相等，选弱的（即实力小的）
                opp_id = prev(it)->second; // 因为prev(it)实力小
            }
        }
        cout << id << " " << opp_id << endl;

        // 将新会员加入
        mp[power] = id;
    }
    return 0;
}
