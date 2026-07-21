/*
 * 题目：函数对象的过滤器
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/4/
 *
 * 题目要求：
 * 实现区间谓词 FilterClass，使其判断 low < x < high，并配合给定 Filter 算法过滤 int 与自定义类型 A。
 *
 * 输入：
 * 多组数据：每组先给边界 m、n，随后给 k 以及 k 个整数。
 *
 * 输出：
 * 按输入顺序输出严格位于 (m,n) 内的数，共输出两遍。
 */

#include <iostream>
#include <vector>
using namespace std;


struct A {
	int v;
	A() { }
	A(int n):v(n) { };
	bool operator<(const A & a) const {
		return v < a.v;
	}
};
template <class T>
struct FilterClass{//判断一个元素是否大于给定的下界 m 且小于上界 n
	T low,high; // 存储下界和上界
	FilterClass(T m, T n) : low(m), high(n) {}  // 构造函数，初始化边界
	bool operator()(const T& x) const {         // 重载函数调用运算符
	    return low < x && x < high;             // 判断 x 是否在区间内
    }
	
};
template <class T>
void Print(T s,T e)
{
	for(;s!=e; ++s)
		cout << *s << ",";
	cout << endl;
}
template <class T1, class T2,class T3>
T2 Filter( T1 s,T1 e, T2 s2, T3 op) 
{
	for(;s != e; ++s) {
		if( op(*s)) {
			* s2 = * s;
			++s2;
		}
	}
	return s2;
}

ostream & operator <<(ostream & o,A & a)
{
	o << a.v;
	return o;
}
vector<int> ia;
vector<A> aa; 
int main()
{
	int m,n;
	while(cin >> m >> n) {
		ia.clear();
		aa.clear(); 
		int k,tmp;
		cin >> k;
		for(int i = 0;i < k; ++i) {
			cin >> tmp; 
			ia.push_back(tmp);
			aa.push_back(tmp); 
		}
		vector<int> ib(k);
		vector<A> ab(k);
		vector<int>::iterator p =  Filter(ia.begin(),ia.end(),ib.begin(),FilterClass<int>(m,n));
		Print(ib.begin(),p);
		vector<A>::iterator pp = Filter(aa.begin(),aa.end(),ab.begin(),FilterClass<A>(m,n));
		Print(ab.begin(),pp);
		
	}
	return 0;
}
