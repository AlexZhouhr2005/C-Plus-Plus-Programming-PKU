/*
 * 题目：全面的MyString
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw5/1/
 *
 * 题目要求：
 * 补全动态字符串类 MyString，要求深复制并支持构造、赋值、拼接、+=、下标、比较、流输出和用 operator()(start,len) 取子串；同时能用于 qsort。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 输出主程序中 1 至 11 的字符串操作结果、排序结果和两个子串。
 */

class MyString {
private:
    char* str;
public:
    // 构造函数
    MyString() {
        str = new char[1];
        str[0] = '\0';
    }
    MyString(const char* s) {
        if (s) {
            int len = strlen(s);
            str = new char[len + 1];
            strcpy(str, s);
        } else {
            str = new char[1];
            str[0] = '\0';
        }
    }
    MyString(const MyString& other) {
        int len = strlen(other.str);
        str = new char[len + 1];
        strcpy(str, other.str);
    }
    // 析构函数
    ~MyString() {
        delete[] str;
    }
    // 赋值运算符
    MyString& operator=(const MyString& other) {
        if (this == &other) return *this;
        delete[] str;
        int len = strlen(other.str);
        str = new char[len + 1];
        strcpy(str, other.str);
        return *this;
    }
    MyString& operator=(const char* s) {
        delete[] str;
        if (s) {
            int len = strlen(s);
            str = new char[len + 1];
            strcpy(str, s);
        } else {
            str = new char[1];
            str[0] = '\0';
        }
        return *this;
    }
    // 加法运算符（成员函数）
    MyString operator+(const MyString& other) const {
        int len1 = strlen(str);
        int len2 = strlen(other.str);
        char* temp = new char[len1 + len2 + 1];
        strcpy(temp, str);
        strcat(temp, other.str);
        MyString result(temp);
        delete[] temp;
        return result;
    }
    // 友元函数支持 const char* + MyString
    friend MyString operator+(const char* s, const MyString& ms) {
        MyString temp(s);
        return temp + ms;
    }
    // += 运算符
    MyString& operator+=(const MyString& other) {
        int len1 = strlen(str);
        int len2 = strlen(other.str);
        char* temp = new char[len1 + len2 + 1];
        strcpy(temp, str);
        strcat(temp, other.str);
        delete[] str;
        str = temp;
        return *this;
    }
    // 下标运算符
    char& operator[](int index) {
        return str[index];
    }
    const char& operator[](int index) const {
        return str[index];
    }
    // 比较运算符
    bool operator<(const MyString& other) const {
        return strcmp(str, other.str) < 0;
    }
    bool operator>(const MyString& other) const {
        return strcmp(str, other.str) > 0;
    }
    bool operator==(const MyString& other) const {
        return strcmp(str, other.str) == 0;
    }
    // 输出运算符
    friend ostream& operator<<(ostream& os, const MyString& ms) {
        os << ms.str;
        return os;
    }
    // 子串函数
    MyString operator()(int start, int len) const {
        char* temp = new char[len + 1];
        for (int i = 0; i < len; ++i) {
            temp[i] = str[start + i];
        }
        temp[len] = '\0';
        MyString result(temp);
        delete[] temp;
        return result;
    }
};
