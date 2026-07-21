/*
 * 题目：简单的SumArray
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/1/
 *
 * 题目要求：
 * 编写通用 SumArray 函数模板，对半开区间 [start,end) 求和；元素既可能是 string，也可能是 int。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 TomJackMaryJohn，下一行输出 10。
 */

#include <iostream>
#include <string>
using namespace std;
template <class T>
T SumArray(T* start,T* end)
{T sum=T();
for (T* p=start;p!=end;p++)
  sum=sum+*p;
  return sum;
}


int main() {
	string array[4] = { "Tom","Jack","Mary","John"};
	cout << SumArray(array,array+4) << endl;
	int a[4] = { 1, 2, 3, 4};  //提示：1+2+3+4 = 10
	cout << SumArray(a,a+4) << endl;
	return 0;
}
