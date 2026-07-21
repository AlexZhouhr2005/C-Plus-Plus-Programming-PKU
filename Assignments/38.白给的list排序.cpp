/*
 * 题目：白给的list排序
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/5/
 *
 * 题目要求：
 * 补全 list::sort 的比较对象，将给定的五个 double 按从大到小排序。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 9.8,7.3,3.4,2.6,1.2,。
 */

#include <cstdio>
#include <iostream>
#include <algorithm>
#include <list>
using namespace std;
int main()
{	
	double a[] = {1.2,3.4,9.8,7.3,2.6};
	list<double> lst(a,a+5);
	lst.sort([](double x,double y){return x>y;}

);
	
	for(list<double>::iterator i  = lst.begin(); i != lst.end(); ++i) 
		cout << * i << "," ;
    return 0;
}
