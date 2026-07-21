/*
 * 题目：很难蒙混过关的CArray3d三维数组模板类
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw8/3/
 *
 * 题目要求：
 * 实现三维数组模板 CArray3D，元素类型任意，支持 a[i][j][k] 三级下标访问，并拥有正确的动态内存管理。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 按样例格式分层输出 int 三维数组和 double 三维数组。
 */

#include <iostream>
#include <iomanip> 
#include <cstring>
using namespace std;
template <class T>
class CArray3D
{
public:
    CArray3D(int d1, int d2, int d3) : x(d1), y(d2), z(d3) {
        data = new T[x * y * z]; //分配连续内存，尺寸为 x*y*z
    }
    ~CArray3D() {
        delete[] data;
    }
    class Slice2D {
    private:
        T* p;//指向该层起始地址的指针。
        int cols;  // 每行元素个数，即第三维大小
    public:
        Slice2D(T* _p, int c) : p(_p), cols(c) {}
        T* operator[](int j) {
            return p + j * cols;   // 返回指向第 j 行首的指针
        }
        operator T*() {             // 转换为指向本层起始的指针
            return p;
        }
    };
    Slice2D operator[](int i) {
        return Slice2D(data + i * y * z, z);  // 第 i 层的起始地址
    }
private:
    T* data;
    int x, y, z;
};

CArray3D<int> a(3,4,5);
CArray3D<double> b(3,2,2);
void PrintA()
{
	for(int i = 0;i < 3; ++i) {
		cout << "layer " << i << ":" << endl;
		for(int j = 0; j < 4; ++j) {
			for(int k = 0; k < 5; ++k) 
				cout << a[i][j][k] << "," ;
			cout << endl;
		}
	}
}
void PrintB()
{
	for(int i = 0;i < 3; ++i) {
		cout << "layer " << i << ":" << endl;
		for(int j = 0; j < 2; ++j) {
			for(int k = 0; k < 2; ++k) 
				cout << b[i][j][k] << "," ;
			cout << endl;
		}
	}
}

int main()
{

	int No = 0;
	for( int i = 0; i < 3; ++ i ) {
		a[i];
		for( int j = 0; j < 4; ++j ) {
			a[j][i];
			for( int k = 0; k < 5; ++k )
				a[i][j][k] = No ++;
			a[j][i][i];	
		}
	}
	PrintA();
	memset(a[1],-1 ,20*sizeof(int));	
	memset(a[1],-1 ,20*sizeof(int));
	PrintA(); 
	memset(a[1][1],0 ,5*sizeof(int));	
	PrintA();

	for( int i = 0; i < 3; ++ i )
		for( int j = 0; j < 2; ++j )
			for( int k = 0; k < 2; ++k )
				b[i][j][k] = 10.0/(i+j+k+1);
	PrintB();
	int n = a[0][1][2];
	double f = b[0][1][1];
	cout << "****" << endl;
	cout << n << "," << f << endl;
		
	return 0;
}
