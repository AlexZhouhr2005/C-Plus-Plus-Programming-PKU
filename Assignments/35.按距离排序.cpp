/*
 * 题目：按距离排序
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/2/
 *
 * 题目要求：
 * 实现函数对象模板 Closer。按元素到给定基准的距离升序比较；距离相同时按元素自身从小到大决定次序。
 *
 * 输入：
 * 多组数据，每组包含整数 n 和字符串 s。
 *
 * 输出：
 * 分别输出整数数组按到 n 的距离排序结果，以及字符串数组按长度与 s 的长度差排序结果。
 */

#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>
using namespace std;
template <class T1,class T2>
struct Closer {
	T1 pivot; //基准值
	T2 dist;//距离函数
	Closer(const T1&p,T2 d):pivot(p),dist(d){}
	bool operator()(const T1& a,const T1&b) const{
		int da=dist(a,pivot); // a 到基准值的距离
		int db=dist(b,pivot);// b 到基准值的距离
		if(da!=db)return da<db;
		return a<b;
	}

};

int Distance1(int n1,int n2) {
	return abs(n1-n2);
}
int Distance2(const string & s1, const string & s2)
{
	return abs((int)s1.length()- (int) s2.length());
}
int a[10] = { 0,3,1,4,7,9,20,8,10,15};
string b[6] = {"American","Jack","To","Peking","abcdefghijklmnop","123456789"};
int main()
{
	int n;string s;
	while( cin >> n >> s ) {
		sort(a,a+10,Closer<int ,int (*)(int ,int)> (n,Distance1));
		for(int i = 0;i < 10; ++i)
			cout << a[i] << "," ;
		cout << endl;
		sort(b,b+6,Closer<string,int (*)(const string &,const string &  )> (s,Distance2)); 
		for(int i = 0;i < 6; ++i)
			cout << b[i] << "," ;
		cout << endl;
	}
	return 0;
}
