/*
 * 题目：好怪异的返回值
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw1/3/
 *
 * 题目要求：
 * 补全 getElement 的返回类型，使函数调用可以作为赋值表达式的左值，进而修改数组元素。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出修改后的第二个数组元素：10。
 */

#include <iostream>
using namespace std;

int& getElement(int * a, int i)
{
	return a[i];
}
int main()
{
	int a[] = {1,2,3};
	getElement(a,1) = 10;
	cout << a[1] ;
	return 0;
}
