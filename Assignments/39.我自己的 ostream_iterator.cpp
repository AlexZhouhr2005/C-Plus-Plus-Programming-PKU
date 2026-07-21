/*
 * 题目：我自己的 ostream_iterator
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/6/
 *
 * 题目要求：
 * 实现简化版输出迭代器 myostream_iteraotr，使给定 Copy 函数可通过 *x=value 向流写值，并在每个值后追加指定分隔符。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 第一行输出五个整数并以逗号分隔；第二行输出五个 double 并以 -- 分隔。
 */

#include <iostream>
#include <list>
#include <string>
using namespace std;

template <class T1,class T2>
void Copy(T1 s,T1 e, T2 x)
{
	for(; s != e; ++s,++x)
		*x = *s;
}//功能是将从迭代器 s 到 e 之间的元素复制到从迭代器 x 开始的位置。
 
template<class T>
class myostream_iteraotr
{
ostream& os;   // 引用输出流，如 cout
string delim; // 分隔符，每次输出元素后添加
public:
	myostream_iteraotr(ostream& o,const string& d):os(o),delim(d){}// 构造函数：保存输出流引用和分隔符
	myostream_iteraotr& operator*(){return *this;}// 解引用运算符重载：返回自身，目的是让 *x = value 能够调用 operator=
	myostream_iteraotr& operator++(){return *this;}// 前置自增运算符重载：返回自身，实际不需要移动位置
	myostream_iteraotr& operator++(int){return *this;}// 后置自增运算符重载：返回自身，同上
    myostream_iteraotr& operator=(const T& val) {
        os << val << delim;   // 向输出流写入 val 和分隔符
        return *this;
    }
	

};


int main()
{	const int SIZE = 5;
	int a[SIZE] = {5,21,14,2,3};
	double b[SIZE] = { 1.4, 5.56,3.2,98.3,3.3};
	list<int> lst(a,a+SIZE);
	myostream_iteraotr<int> output(cout,",");
	Copy( lst.begin(),lst.end(),output); 
	cout << endl;
	myostream_iteraotr<double> output2(cout,"--");
	Copy(b,b+SIZE,output2);
	return 0;
}
