/*
 * 题目：这个模板并不难
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/6/
 *
 * 题目要求：
 * 补全类模板 myclass，使对象复制传入数组并拥有独立存储，析构时释放内存，Show 按顺序输出元素。
 *
 * 输入：
 * 多组数据：每组先给一个字符串，再给整数 n 和 n 个整数。
 *
 * 输出：
 * 每组先逐字符输出字符串，再逐个输出 n 个整数，每项后带逗号。
 */

#include <iostream>
#include <string>
#include <cstring>
using namespace std;
template <class T>  
class myclass {
private:
    T* p;
    int size;
public:
    myclass(T* arr, int len) {
        size = len;
        p = new T[size];
        for (int i = 0; i < size; ++i)
            p[i] = arr[i];
    }
~myclass( ) {
		delete [] p;
	}
	void Show()
	{
		for( int i = 0;i < size;i ++ ) {
			cout << p[i] << ",";
		}
		cout << endl;
	}
};
int a[100];
int main() {
	char line[100];
	while( cin >> line ) {
		myclass<char> obj(line,strlen(line));;
		obj.Show();
		int n;
		cin >> n;
		for(int i = 0;i < n; ++i)
			cin >> a[i];
		myclass<int> obj2(a,n);
		obj2.Show();
	}
	return 0;
}
