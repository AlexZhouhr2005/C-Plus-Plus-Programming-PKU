/*
 * 题目：别叫，这个大整数已经很简化了!
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw4/5/
 *
 * 题目要求：
 * 补全最多 200 位的非负大整数类 CHugeInt，支持从字符串和 int 构造、双向加法、+=、前置/后置 ++ 以及流输出。
 *
 * 输入：
 * 多组数据，每组包含非负大整数 s 和可由 int 表示的非负整数 n。
 *
 * 输出：
 * 每组按主程序的六条输出语句输出六行结果。
 */

#include <iostream> 
#include <cstring> 
#include <cstdlib> 
#include <cstdio> 
using namespace std;
const int MAX = 110; 
class CHugeInt {
private:
    char digits[210];  // 低位在前，每个元素存储0-9的数值
    int len;           // 当前位数
public:
    // 默认构造函数
    CHugeInt() : len(0) {}
    
    // 从字符串构造
    CHugeInt(const char* s) {
        len = strlen(s);
        for (int i = 0; i < len; ++i) {
            digits[i] = s[len - 1 - i] - '0';
        }
    }
    
    // 从int构造
    CHugeInt(int n) {
        if (n == 0) {
            digits[0] = 0;
            len = 1;
        } else {
            len = 0;
            while (n) {
                digits[len++] = n % 10;
                n /= 10;
            }
        }
    }
    
    // 加法友元
    friend CHugeInt operator+(const CHugeInt& a, const CHugeInt& b) {
        CHugeInt res;
        int carry = 0;
        int i = 0;
        while (i < a.len || i < b.len || carry) {
            int sum = carry;
            if (i < a.len) sum += a.digits[i];
            if (i < b.len) sum += b.digits[i];
            res.digits[res.len++] = sum % 10;
            carry = sum / 10;
            ++i;
        }
        return res;
    }
    
    // +=运算符
    CHugeInt& operator+=(const CHugeInt& other) {
        *this = *this + other;
        return *this;
    }
    
    // 前置++
    CHugeInt& operator++() {
        *this += CHugeInt(1);
        return *this;
    }
    
    // 后置++
    CHugeInt operator++(int) {
        CHugeInt temp = *this;
        ++*this;
        return temp;
    }
    
    // 输出友元
    friend ostream& operator<<(ostream& os, const CHugeInt& h) {
        if (h.len == 0) os << 0;
        else {
            for (int i = h.len - 1; i >= 0; --i) {
                os << char(h.digits[i] + '0');
            }
        }
        return os;
    }
};
int  main() 
{ 
	char s[210];
	int n;

	while (cin >> s >> n) {
		CHugeInt a(s);
		CHugeInt b(n);

		cout << a + b << endl;
		cout << n + a << endl;
		cout << a + n << endl;
		b += n;
		cout  << ++ b << endl;
		cout << b++ << endl;
		cout << b << endl;
	}
	return 0;
}
