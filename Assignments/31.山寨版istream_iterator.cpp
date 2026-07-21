/*
 * 题目：山寨版istream_iterator
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/5/
 *
 * 题目要求：
 * 模仿 istream_iterator 实现 CMyistream_iterator：构造时读取一个值，* 返回当前值，++ 继续从绑定的输入流读取。
 *
 * 输入：
 * 第一行是测试组数 t；每组包含三个整数和两个无空格字符串。
 *
 * 输出：
 * 每组两行：第一行输出第一个整数，第二行原样输出该组的三个整数和两个字符串。
 */

#include <iostream>
#include <string>

using namespace std;
template <class T>
class CMyistream_iterator
{
private:
	istream& is; // 引用一个输入流（如 cin）
	T value;
public:
	CMyistream_iterator(istream& in) : is(in) {
        is >> value;}
    T operator*()const{ // 解引用运算符：返回当前存储的值（不修改）
    	return value;
	}
	CMyistream_iterator& operator++(){  // 前置++运算符：从流中读取下一个值，覆盖当前值，并返回自身引用
		is>>value;
		return *this;
	}
	CMyistream_iterator operator++(int) {// 后置++
    CMyistream_iterator tmp = *this;  // 保存当前状态
    ++(*this);                         // 调用前置自增读取下一个值
    return tmp;                         // 返回自增前的迭代器
}
};



int main()  
{ 
	int t;
	cin >> t;
	while( t -- ) {
		 CMyistream_iterator<int> inputInt(cin);
		 int n1,n2,n3;
		 n1 = * inputInt; //读入 n1
		 int tmp = * inputInt;
		 cout << tmp << endl;
		 inputInt ++;   
		 n2 = * inputInt; //读入 n2
		 inputInt ++;
		 n3 = * inputInt; //读入 n3
		 cout << n1 << " " << n2<< " " << n3 << " ";
		 CMyistream_iterator<string> inputStr(cin);
		 string s1,s2;
		 s1 = * inputStr;
		 inputStr ++;
		 s2 = * inputStr;
		 cout << s1 << " " << s2 << endl;
	}
	 return 0;  
}
