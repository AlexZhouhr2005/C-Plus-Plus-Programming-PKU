/*
 * 题目：排序，又见排序!
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/7/
 *
 * 题目要求：
 * 只编写一个 mysort 函数模板，根据传入比较函数，对任意类型的随机访问区间排序。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 依次输出整数升序、整数降序，以及 double 数组指定子区间升序后的结果。
 */

#include <iostream>
using namespace std;

bool Greater2(int n1,int n2) 
{
	return n1 > n2;
}
bool Greater1(int n1,int n2) 
{
	return n1 < n2;
}
bool Greater3(double d1,double d2)
{
	return d1 < d2;
}

template <class T1, class T2>
void mysort(T1 start, T1 end, T2 cmp) {
    for (T1 i = start; i != end; ++i) {
        for (T1 j = start; j + 1 != end; ++j) {
            if (cmp(*(j + 1), *j)) {
                auto tmp = *j;
                *j = *(j + 1);
                *(j + 1) = tmp;
            }
        }
    }
}

#define NUM 5
int main()
{
    int an[NUM] = { 8,123,11,10,4 };
    mysort(an,an+NUM,Greater1); //从小到大排序 
    for( int i = 0;i < NUM; i ++ )
       cout << an[i] << ",";
    mysort(an,an+NUM,Greater2); //从大到小排序 
    cout << endl;
    for( int i = 0;i < NUM; i ++ )
        cout << an[i] << ","; 
    cout << endl;
    double d[6] = { 1.4,1.8,3.2,1.2,3.1,2.1};
    mysort(d+1,d+5,Greater3); //将数组从下标1到下标4从小到大排序 
    for( int i = 0;i < 6; i ++ )
         cout << d[i] << ","; 
	return 0;
}
