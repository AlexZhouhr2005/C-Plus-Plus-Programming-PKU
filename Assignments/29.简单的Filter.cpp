/*
 * 题目：简单的Filter
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/3/
 *
 * 题目要求：
 * 编写 Filter 函数模板，把满足谓词的元素复制到目标区间，并返回目标区间的新末尾。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出长度大于 3 的字符串 MikeJackLucy，以及大于 2 的整数 3,4,5,。
 */


#include <iostream>
#include <string>
using namespace std;
template <class T, class Pred>
T* Filter(T* start,T* end,T* output,Pred pred){
	T* dest=output;
	for(T* p=start;p!=end;++p){
		if(pred(*p)){
			*dest++=*p;
		}
	}


	return dest;}
bool LargerThan2(int n)
{
	return n > 2;
}
bool LongerThan3(string s) 
{
	return s.length() > 3;
}

string as1[5] = {"Tom","Mike","Jack","Ted","Lucy"};
string as2[5];
int  a1[5] = { 1,2,3,4,5};
int a2[5];
int main() {
	string * p = Filter(as1,as1+5,as2,LongerThan3);
	for(int i = 0;i < p - as2; ++i)
		cout << as2[i];
	cout << endl; 
	int * p2 = Filter(a1,a1+5,a2,LargerThan2);
	for(int i = 0;i < p2-a2; ++i)
		cout << a2[i] << ",";
	return 0;
}
