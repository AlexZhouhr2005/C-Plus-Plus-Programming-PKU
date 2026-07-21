/*
 * 题目：惊呆！Point竟然能这样输入输出
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw4/3/
 *
 * 题目要求：
 * 补全 Point 的流提取和流插入运算符，使 cin >> p 可以读取坐标，cout << p 可以按 x,y 输出。
 *
 * 输入：
 * 多组数据，每组两个整数。
 *
 * 输出：
 * 每组输出一行 x,y。
 */

#include <iostream> 
using namespace std;
class Point { 
	private: 
		int x; 
		int y; 
	public: 
		Point() { };
        friend istream& operator>>(istream& in,Point& p){
        	in>>p.x>>p.y;
        	return in;
		}
		friend ostream& operator<<(ostream& out,Point& p){
			out<<p.x<<","p.y;
			return out;
		}
}; 
int main() 
{ 
 	Point p;
 	while(cin >> p) {
 		cout << p << endl;
	 }
	return 0;}
