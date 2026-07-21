/*
 * 题目：这个指针哪来的
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw3/4/
 *
 * 题目要求：
 * 为 A 补充常量成员函数 getPointer，使 const 对象可以取得指向自身的 const 指针。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 10。
 */

#include <iostream>
using namespace std;

struct A
{
	int v;
	A(int vv):v(vv) { }
    const A* getPointer() const{return this;} //返回一个地址
	
};

int main()
{
	const A a(10);
	const A * p = a.getPointer();
	cout << p->v << endl;
	return 0;
}
