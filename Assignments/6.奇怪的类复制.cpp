/*
 * 题目：奇怪的类复制
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw2/002/
 *
 * 题目要求：
 * 补全 Sample 类的构造与复制行为，使复制初始化、按值传参、整数转换构造和普通赋值产生题目指定结果。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 依次输出 9、22、5，每个结果按原主程序格式显示。
 */

#include <iostream>
using namespace std;
class Sample {
public:
	int v;
    Sample(){}   //默认构造函数
    Sample(int x):v(x){}
    Sample(const Sample& s){v=s.v+2;}
	
};
void PrintAndDouble(Sample o)
{
	cout << o.v;
	cout << endl;
}
int main()
{
	Sample a(5);
	Sample b = a;
	PrintAndDouble(b); //用b去初始化o,A o(b)
	Sample c = 20;
	PrintAndDouble(c);
	Sample d;
	d = a;
	cout << d.v;
	return 0;
}
