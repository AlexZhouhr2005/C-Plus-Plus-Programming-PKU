/*
 * 题目：goodcopy
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/1/
 *
 * 题目要求：
 * 实现 GoodCopy 类模板，正确复制 [first,last) 到目标位置；源区间和目标区间可能重叠，不能因覆盖导致数据错误。
 *
 * 输入：
 * 第一行是组数 t；每组给 n、n 个整数和 n 个字符串。
 *
 * 输出：
 * 每组把整数原序输出两次，再把字符串原序输出两次，均以逗号分隔。
 */

#include <iostream>
using namespace std;

template <class T>
struct GoodCopy {
	void operator()(T* first,T* last,T* dest){
		if (dest>=first&&dest<last){  // 若目标位置 dest 位于源区间 [first, last) 内
			T* src=last;
			T* dst=dest+(last-first);
			while (src!=first){
				*(--dst)=(*--src);
			}
		}else{
			while(first!=last){
				*dest++=*first++;
			}
		}
	}
    
};

int a[200];
int b[200];
string c[200];
string d[200];

template <class T>
void Print(T s,T e) {
	for(; s != e; ++s)
		cout << * s << ",";
	cout << endl;
}

int main()
{
	int t;
	cin >> t;
	while( t -- ) {
		int m ;
		cin >> m;
		for(int i = 0;i < m; ++i)
			cin >> a[i];
		GoodCopy<int>()(a,a+m,b);
		Print(b,b+m);
		GoodCopy<int>()(a,a+m,a+m/2);
		Print(a+m/2,a+m/2 + m);

		for(int i = 0;i < m; ++i)
			cin >> c[i];
		GoodCopy<string>()(c,c+m,d);
		Print(c,c+m);
		GoodCopy<string>()(c,c+m,c+m/2);
		Print(c+m/2,c+m/2 + m);
	}
	return 0;
}
