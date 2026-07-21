/*
 * 题目：继承自string的MyString
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw5/2/
 *
 * 题目要求：
 * 以 std::string 为基类补全 MyString，提供必要构造函数，并实现 operator()(start,len) 返回指定子串，使其兼容 string
 * 的赋值、拼接、下标、排序和输出。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出主程序中 1 至 11 的字符串操作结果、排序结果和两个子串。
 */

#include <cstdlib>
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
class MyString:public string //不需要重载 << 运算符，因为 MyString 是 string 的派生类，而 string 类已经重载了 << 运算符用于输出
{public:
	MyString():string(){}
	MyString(const char*s):string(s){}
	MyString(const string& s):string(s){}
	string operator()(int start,int len)const{
		return substr(start,len);//从start开始len个字节
	}
	

};


int main()
{
	MyString s1("abcd-"),s2,s3("efgh-"),s4(s1);
	MyString SArray[4] = {"big","me","about","take"};
	cout << "1. " << s1 << s2 << s3<< s4<< endl;
	s4 = s3;
	s3 = s1 + s3;
	cout << "2. " << s1 << endl;
	cout << "3. " << s2 << endl;
	cout << "4. " << s3 << endl;
	cout << "5. " << s4 << endl;
	cout << "6. " << s1[2] << endl;
	s2 = s1;
	s1 = "ijkl-";
	s1[2] = 'A' ;
	cout << "7. " << s2 << endl;
	cout << "8. " << s1 << endl;
	s1 += "mnop";
	cout << "9. " << s1 << endl;
	s4 = "qrst-" + s2;
	cout << "10. " << s4 << endl;
	s1 = s2 + s4 + " uvw " + "xyz";
	cout << "11. " << s1 << endl;
        sort(SArray,SArray+4);
	for( int i = 0;i < 4;i ++ )
	cout << SArray[i] << endl;
	//s1的从下标0开始长度为4的子串
	cout << s1(0,4) << endl;
	//s1的从下标5开始长度为10的子串
	cout << s1(5,10) << endl;
	return 0;
}
