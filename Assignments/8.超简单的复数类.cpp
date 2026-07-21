/*
 * 题目：超简单的复数类
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw2/003/
 *
 * 题目要求：
 * 在不增加数据成员的前提下补全 Complex，使对象可以接收形如 "3+4i" 的字符串赋值，并由 Print 输出实部和虚部。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出 3+4i 和 5+6i，各占一行。
 */

#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;
class Complex {
private:
    double r,i;
public:
    void Print() {
        cout << r << "+" << i << "i" << endl;
    }
    Complex& operator=(const char*s){
    	char*end;
    	r=strtod(s,&end); //strtod 是 C/C++ 标准库中的一个函数，用于将字符串转换为 double 类型数值
    	i=strtod(end+1,&end); 
    	return *this;
	}
};
int main() {
    Complex a;
    a = "3+4i"; a.Print();
    a = "5+6i"; a.Print();
    return 0;
}
