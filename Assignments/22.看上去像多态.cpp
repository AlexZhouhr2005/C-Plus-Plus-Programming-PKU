/*
 * 题目：看上去像多态
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw6/1/
 *
 * 题目要求：
 * 补全派生类 D，使其构造基类部分和自身成员，并按主程序体现同名函数隐藏以及通过基类指针调用非虚函数的行为。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 按 OJ 指定顺序输出 D::Fun、B::Fun、对象中基类值与派生类值。
 */

#include <iostream>
using namespace std;
class B { 
	private: 
		int nBVal; 
	public: 
		void Print() 
		{ cout << "nBVal="<< nBVal << endl; } 
		void Fun() 
		{cout << "B::Fun" << endl; } 
		B ( int n ) { nBVal = n;} 
};
class D:public B{
private:
	int nDVal;
public:
	D(int n):B(3*n),nDVal(n){}
	void Fun(){
		cout<<"D::Fun"<<endl;
	}
	void Print(){
		B::Print();
		cout<<"nDVal="<<nDVal<<endl;
	}
	
};
int main() { 
	B * pb; D * pd; 
	D d(4); d.Fun(); 
	pb = new B(2); pd = new D(8); 
	pb -> Fun(); pd->Fun(); 
	pb->Print (); pd->Print (); 
	pb = & d; pb->Fun(); 
	pb->Print(); 
	return 0;
}
