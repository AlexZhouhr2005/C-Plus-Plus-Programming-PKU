/*
 * 题目：魔兽世界之一：备战
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw3/5/
 *
 * 题目要求：
 * 模拟红、蓝两个司令部制造 dragon、ninja、iceman、lion、wolf。
 * 双方按各自固定循环顺序，在每个整点尝试制造当前可负担的武士；若当前类型无法制造则继续尝试后续类型，五种均无法制造时停止。记录编号、剩余生命元、各类型数量和全部出生或停产事件。
 *
 * 输入：
 * 第一行是测试组数。每组先给两个司令部共同的初始生命元 M，再给五种武士按 dragon、ninja、iceman、lion、wolf 顺序的生命值。
 *
 * 输出：
 * 每组先输出 Case:n；随后按时间顺序输出红方、蓝方的制造或停止事件。时间用三位小时表示，事件格式与 OJ 题面一致。
 */

#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

// 五种武士的名称，索引顺序：0-dragon, 1-ninja, 2-iceman, 3-lion, 4-wolf
const char* names[5] = {"dragon", "ninja", "iceman", "lion", "wolf"};

// 红方制造顺序：iceman(2), lion(3), wolf(4), ninja(1), dragon(0)
const int redOrder[5] = {2, 3, 4, 1, 0};
// 蓝方制造顺序：lion(3), dragon(0), ninja(1), iceman(2), wolf(4)
const int blueOrder[5] = {3, 0, 1, 2, 4};

// 司令部结构体
struct Headquarter {
    int life;           // 剩余生命元
    int counts[5];      // 每种武士的数量
    int nextIdx;        // 下一个要尝试的武士在顺序数组中的下标
    int total;          // 已制造武士总数（用于编号）
    bool stopped;       // 是否已停止制造
    const char* color;  // 司令部颜色 "red" 或 "blue"
    const int* order;   // 指向本司令部的制造顺序数组
};

int main() {
    int T;
    cin >> T;                       // 测试数据组数
    for (int caseNum = 1; caseNum <= T; caseNum++) {
        int M;
        cin >> M;                    // 每个司令部初始生命元
        int lifeValue[5];             // 五种武士的生命值，按输入顺序
        for (int i = 0; i < 5; i++) {
            cin >> lifeValue[i];
        }

        // 初始化红方司令部
        Headquarter red, blue;
        red.life = blue.life = M;
        memset(red.counts, 0, sizeof(red.counts));
        memset(blue.counts, 0, sizeof(blue.counts));
        red.nextIdx = blue.nextIdx = 0;
        red.total = blue.total = 0;
        red.stopped = blue.stopped = false;
        red.color = "red";
        blue.color = "blue";
        red.order = redOrder;
        blue.order = blueOrder;

        printf("Case:%d\n", caseNum);
        int time = 0;                  // 当前整点时间（小时）
        while (!red.stopped || !blue.stopped) {
            // 处理红方（同一时间先红后蓝）
            if (!red.stopped) {
                int start = red.nextIdx;   // 本次尝试的起始位置
                bool made = false;
                // 循环尝试顺序中的五种武士
                for (int i = 0; i < 5; i++) {
                    int idx = (start + i) % 5;           // 当前尝试的顺序位置
                    int type = red.order[idx];            // 武士类型索引
                    int need = lifeValue[type];           // 所需生命值
                    if (red.life >= need) {                // 生命元足够
                        red.life -= need;
                        red.counts[type]++;
                        red.total++;
                        // 输出武士降生事件
                        printf("%03d %s %s %d born with strength %d,%d %s in %s headquarter\n",
                               time, red.color, names[type], red.total, need,
                               red.counts[type], names[type], red.color);
                        red.nextIdx = (idx + 1) % 5;       // 下次从下一个顺序开始
                        made = true;
                        break;
                    }
                }
                if (!made) {                                // 所有武士都无法制造
                    red.stopped = true;
                    printf("%03d %s headquarter stops making warriors\n", time, red.color);
                }
            }

            // 处理蓝方
            if (!blue.stopped) {
                int start = blue.nextIdx;
                bool made = false;
                for (int i = 0; i < 5; i++) {
                    int idx = (start + i) % 5;
                    int type = blue.order[idx];
                    int need = lifeValue[type];
                    if (blue.life >= need) {
                        blue.life -= need;
                        blue.counts[type]++;
                        blue.total++;
                        printf("%03d %s %s %d born with strength %d,%d %s in %s headquarter\n",
                               time, blue.color, names[type], blue.total, need,
                               blue.counts[type], names[type], blue.color);
                        blue.nextIdx = (idx + 1) % 5;
                        made = true;
                        break;
                    }
                }
                if (!made) {
                    blue.stopped = true;
                    printf("%03d %s headquarter stops making warriors\n", time, blue.color);
                }
            }
            time++;                     // 进入下一个整点
        }
    }
    return 0;
}
