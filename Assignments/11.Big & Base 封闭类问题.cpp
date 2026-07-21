/*
 * 题目：Big & Base 封闭类问题
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw3/2/
 *
 * 题目要求：
 * 补全封闭类 Big 的构造过程，使成员 v 和成员对象 Base::k 都以输入 n 初始化，并保证复制构造得到相同数据。
 *
 * 输入：
 * 多组数据，每组一个整数 n。
 *
 * 输出：
 * 每组输出两行，每行均为 n,n。
 */

#include <iostream>
#include <string>
using namespace std;
class Base {
public:
	int k;
	Base(int n):k(n) { }
};
class Big
{
public:
	int v;
	Base b;
    Big(int n):v(n),b(n){}
	
};
int main()
{
	int n;
	while(cin >>n) {
		Big a1(n);
		Big a2 = a1;
		cout << a1.v << "," << a1.b.k << endl;
		cout << a2.v << "," << a2.b.k << endl;
	}
}
