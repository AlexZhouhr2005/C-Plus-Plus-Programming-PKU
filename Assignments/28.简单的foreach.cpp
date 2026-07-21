/*
 * 题目：简单的foreach
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/2/
 *
 * 题目要求：
 * 编写 MyForeach 函数模板，对指定区间的每个元素调用传入函数；既要支持按值打印字符串，也要支持按引用递增整数。
 *
 * 输入：
 * 多组数据：每组先给 m、n，下一行有 m 个字符串，再下一行有 n 个整数。
 *
 * 输出：
 * 每组先输出拼接后的字符串，再输出所有整数加 1 后的结果。
 */

#include <iostream>
#include <string>
using namespace std;
template<class T,class Func>
void MyForeach(T* start,T* end,Func op){
	for(T* p=start;p!=end;p++)
	op(*p);
}

void Print(string s)
{
	cout << s;
}
void Inc(int & n)
{
	++ n;
}
string array[100];
int a[100];
int main() {
	int m,n;
	while(cin >> m >> n) {
		for(int i = 0;i < m; ++i)
			cin >> array[i];
		for(int j = 0; j < n; ++j)
			cin >> a[j];
		MyForeach(array,array+m,Print);		 
		cout << endl;
		MyForeach(a,a+n,Inc);		 
		for(int i = 0;i < n; ++i)
			cout << a[i] << ",";
		cout << endl;
	}
	return 0;
}
