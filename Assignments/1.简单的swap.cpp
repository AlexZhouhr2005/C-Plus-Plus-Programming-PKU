/*
 * 题目：简单的swap
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw1/1/
 *
 * 题目要求：
 * 补全 swap 的形参，使函数通过引用交换两个 A 对象的 x 成员。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出交换后的两个成员值：5,3。
 */

#include <iostream>
using namespace std;
class A
{
	public:
	int x;
	int getX() { return x; }	
};
void swap(A&a,A&b)

{
	int  tmp = a.x;
	a.x = b.x;
	b.x = tmp;
}
int main()
{
	A a,b;
	a.x = 5;
	b.x = 3;
	swap(a,b);
	cout << a.getX() << "," << b.getX();
	return 0;
}
