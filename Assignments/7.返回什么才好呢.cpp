/*
 * 题目：返回什么才好呢
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw3/1/
 *
 * 题目要求：
 * 补全 A 类：默认对象的 val 为 123；GetObj 返回可赋值的对象成员；A(n) 能用于给该返回值赋值。
 *
 * 输入：
 * 多组数据，每组两个整数 m、n。
 *
 * 输出：
 * 先输出 123；随后每组数据依次输出 m 和 n，各占一行。
 */

#include <iostream>
using namespace std;
class A {
public:
	int val;

	A(int x) :val(x){}
	A() :val(123){}
	int& GetObj(){return val;}
	operator int(){return val;}
	
};
int main()
{
	int m,n;
	A a;
	cout << a.val << endl;
	while(cin >> m >> n) {
		a.GetObj() = m;
		cout << a.val << endl;
		a.GetObj() = A(n);  //类型转换运算符（如 operator int()）：在需要将对象隐式转换为目标类型时自动调用。
		cout << a.val<< endl;
	}
	return 0;
}
