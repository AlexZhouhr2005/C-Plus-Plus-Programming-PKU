/*
 * 题目：Fun和Do
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw6/2/
 *
 * 题目要求：
 * 补全 Call 的参数类型，使传入 C 对象后，非虚函数 Fun 调用 A::Fun，虚函数 Do 动态绑定到 C::Do。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 A::Fun 和 C::Do。
 */

#include <iostream> 
using namespace std;
class A { 
	private: 
	int nVal; 
	public: 
	void Fun() 
	{ cout << "A::Fun" << endl; }; 
	void Do() 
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
void Call(B& p

) { 
	p.Fun(); p.Do(); 
} 
int main() { 
	C c; 
	Call( c); 
	return 0;
}
