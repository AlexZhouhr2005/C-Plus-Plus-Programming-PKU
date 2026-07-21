/*
 * 题目：二维数组类
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw4/4/
 *
 * 题目要求：
 * 实现二维数组类 Array2，支持构造、析构、深复制赋值、a[i][j] 和 a(i,j) 两种访问方式。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 按主程序依次输出 3×4 数组，打印 next 后再输出复制得到的数组。
 */

#include <iostream>
#include <cstring>
using namespace std;

class Array2 {
private:
	int rows,cols;
	int* data;
public:
	Array2():rows(0),cols(0),data(nullptr){}//无参构造函数：初始化为空数组
	Array2(int r,int c):rows(r),cols(c){data=new int[r*c];}
	~Array2(){delete []data;}
	Array2(const Array2& other):rows(other.rows),cols(other.cols){
		data=new int[rows * cols];
		memcpy(data,other.data,sizeof(int)*rows*cols);  
	}// 拷贝构造函数：深拷贝
	Array2& operator=(const Array2& other){
		if(this!=&other){
			delete[] data;
			rows=other.rows;
			cols=other.cols;
			data=new int[rows*cols];
			memcpy(data,other.data,sizeof(int)*rows*cols);
		}
		return *this;
		
	}
	int* operator[](int i){
		return data+i*cols; // 第 i 行的起始地址
	}
	int& operator()(int i,int j){
		return data[i*cols+j];
	} // 用于 a(i,j) 形式的访问
};

int main() {
    Array2 a(3,4);
    int i,j;
    for(  i = 0;i < 3; ++i )
        for(  j = 0; j < 4; j ++ )
            a[i][j] = i * 4 + j;
    for(  i = 0;i < 3; ++i ) {
        for(  j = 0; j < 4; j ++ ) {
            cout << a(i,j) << ",";
        }
        cout << endl;
    }
    cout << "next" << endl;
    Array2 b;     b = a;
    for(  i = 0;i < 3; ++i ) {
        for(  j = 0; j < 4; j ++ ) {
            cout << b[i][j] << ",";
        }
        cout << endl;
    }
    return 0;
}
