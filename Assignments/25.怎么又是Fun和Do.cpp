/*
 * 题目：怎么又是Fun和Do
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw6/4/
 *
 * 题目要求：
 * 补全 Call 的参数类型，使它可接收 new A() 与 new C()；Fun 按静态类型调用 A::Fun，虚函数 Do 按实际类型分别调用 A::Do 和 C::Do。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 依次输出 A::Fun、A::Do、A::Fun、C::Do。
 */

#include <iostream>
using namespace std;
class A {
	private:
	int nVal;
	public:
	void Fun()
	{ cout << "A::Fun" << endl; };
	virtual void Do()
	{ cout << "A::Do" << endl; }
};
class B:public A {
	public:
	virtual void Do()
	{ cout << "B::Do" << endl;}
};
class C:public B {
	public:
	void Do( )
	{ cout <<"C::Do"<<endl; }
	void Fun()
	{ cout << "C::Fun" << endl; }
};
void Call(A* p) {
	p->Fun(); p->Do();
}
int main() {
	Call( new A());
	Call( new C());
	return 0;
}
