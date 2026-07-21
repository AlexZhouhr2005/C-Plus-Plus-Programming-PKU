/*
 * 题目：哪来的输出
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw2/004/
 *
 * 题目要求：
 * 补全 A 类，使动态对象和自动对象销毁时按各自的 i 值输出，从而体现析构函数的调用顺序。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 先输出 2，再输出 1。
 */

#include <iostream>
using namespace std;
class A {
	public:
		int i;
		A(int x) { i = x; }
    ~A(){cout<<i<<endl;
	}
};
int main()
{
	A a(1);
	A * pa = new A(2);
	delete pa;
	return 0;
}
