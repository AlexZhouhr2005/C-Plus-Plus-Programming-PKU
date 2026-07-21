/*
 * 题目：神秘的数组初始化
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw1/4/
 *
 * 题目要求：
 * 补全指针数组 a 的初始化，使 a[0] 为空、a[2] 指向一个可写整数、a[3] 指向至少含 6 个整数的动态数组。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 123,456。
 */

#include <iostream>
using namespace std;

int main()
{
	int * a[] = {0,0,new int,new int[10]

};
	
	*a[2] = 123;
	a[3][5] = 456;
	if(! a[0] ) {
		cout << * a[2] << "," << a[3][5];
	}
	return 0;
}
