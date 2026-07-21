/*
 * 题目：你真的搞清楚为啥 while(cin >> n) 能成立了吗？
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw7/4/
 *
 * 题目要求：
 * 实现 MyCin，使其支持连续的 >> 操作并可在 while 条件中转换为真假；读到任意 -1 后流对象进入结束状态。
 *
 * 输入：
 * 多组整数，每行两个；数据中保证出现 -1。
 *
 * 输出：
 * 在 -1 出现前，按原样输出每对整数。
 */

#include <iostream>
using namespace std;
class MyCin
{private:
	bool valid;
public:
	MyCin():valid(true){}
	MyCin& operator>>(int&x){
		if(!valid)return *this; // 如果已失效，直接返回自身，不再读数据
		cin>>x;
		if (x == -1) valid = false;// 如果读到的数是 -1，则将流标记为无效
		return *this;}
	operator bool()const{
		return valid;
	}
		
		
	
};
int main()
{
    MyCin m;
    int n1,n2;
    while( m >> n1 >> n2) 
        cout  << n1 << " " << n2 << endl;
    return 0;
}
