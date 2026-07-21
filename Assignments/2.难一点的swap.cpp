/*
 * 题目：难一点的swap
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw1/2/
 *
 * 题目要求：
 * 补全 swap 的形参，使函数交换两个 int 指针本身，而不是交换指针所指的整数。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出交换指向后的值：5,3。
 */

#include <iostream>
using namespace std;

void swap(
int*&a,int*&b
)
{
	int * tmp = a;
	a = b;
	b = tmp;
}
int main()
{
	int a = 3,b = 5;
	int * pa = & a;
	int * pb = & b;
	swap(pa,pb);
	cout << *pa << "," << * pb;
	return 0;
}
