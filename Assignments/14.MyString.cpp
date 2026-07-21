/*
 * 题目：MyString
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw4/1/
 *
 * 题目要求：
 * 补全 MyString，使其正确管理动态字符数组，支持深复制、Copy、从 C 字符串和同类对象赋值，以及使用 << 输出。
 *
 * 输入：
 * 多组数据，每组包含两个不含空格的字符串。
 *
 * 输出：
 * 每组先把第一个字符串输出三次，再把第二个字符串输出三次，逗号分隔。
 */

#include <iostream>
#include <string>
#include <cstring>
using namespace std;
class MyString {
	char * p;
public:
	MyString(const char * s) {
		if( s) {
			p = new char[strlen(s) + 1];
			strcpy(p,s);
		}
		else
			p = NULL;

	}
	~MyString() { if(p) delete [] p; }
	//拷贝构造函数
     MyString(const MyString& other){
     	if(other.p){
     		p=new char[strlen(other.p)+1];
     		strcpy(p,other.p);	
		 }
        else
        	p=NULL;
	 } 
	 //赋值构造函数(MyString类）
	 MyString &operator=(const MyString& other){
	 	if (this==&other)
	      return *this;
	 	delete[] p;
	 	p=new char[strlen(other.p)+1];
	 	strcpy(p,other.p);
	 	return *this;}
	
	//赋值运算符(char字符串）
	MyString &operator=(const char*s){
		delete []p;
		if(s){
			p=new char[strlen(s)+1];
			strcpy(p,s);
		}
		else{
			p=NULL;
		}
		return *this;
	}
	//Copy成员函数
	void Copy(const char* s){
		delete []p;
		if(s){
			p=new char[strlen(s) + 1];
			strcpy(p,s);}
		else{p=NULL;
		}
		}

	
	//输出运算符重载（友元）
	friend ostream& operator<<(ostream &os,const MyString&ms)	{
		os<<ms.p;
		return os;
	}
	 
	  
};
int main()
{
	char w1[200],w2[100];
	while( cin >> w1 >> w2) {
		MyString s1(w1),s2 = s1;
		MyString s3(NULL);
		s3.Copy(w1);
		cout << s1 << "," << s2 << "," << s3 << endl;

		s2 = w2;
		s3 = s2;
		s1 = s3;
		cout << s1 << "," << s2 << "," << s3 << endl;
		
	}
}
