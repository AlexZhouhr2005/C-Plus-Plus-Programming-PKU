/*
 * 题目：这是什么鬼delete
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw6/3/
 *
 * 题目要求：
 * 补全 A 的析构函数声明，使通过 A* 删除实际类型为 B 的对象时，先执行 B 析构再执行 A 析构。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 destructor B，随后输出 destructor A。
 */

#include <iostream> 
using namespace std;
class A 
{ 
public:
	A() { }
    virtual~A(){cout<<"destructor A"<<endl;
	}
}; 
class B:public A { 
	public: 
	~B() { cout << "destructor B" << endl; } 
}; 
int main() 
{ 
	A * pa; 
	pa = new B; 
	delete pa; 
	return 0;
}
