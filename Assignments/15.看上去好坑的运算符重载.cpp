/*
 * 题目：看上去好坑的运算符重载
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw4/2/
 *
 * 题目要求：
 * 补全 MyInt 的运算符，使 objInt-2-1-3 能连续修改对象，并使对象可传给接收 int 的 Inc 函数。
 *
 * 输入：
 * 多组数据，每组一个整数 n。
 *
 * 输出：
 * 每组输出 n-5 和 n-8，用逗号分隔。
 */

#include <iostream> 
using namespace std;
class MyInt 
{ 
	int nVal; 
	public: 
	MyInt( int n) { nVal = n ;}
    MyInt& operator-(int x){
    	nVal-=x;
        return *this;
	}
	operator int()const{
		return nVal;
	}
}; 
int Inc(int n) {
	return n + 1;
}
int main () { 
	int n;
	while(cin >>n) {
		MyInt objInt(n); 
		objInt-2-1-3; 
		cout << Inc(objInt); //把MyInt对象转换为int
		cout <<","; 
		objInt-2-1; 
		cout << Inc(objInt) << endl;
	}
	return 0;
}
