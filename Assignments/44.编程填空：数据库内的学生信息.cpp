/*
 * 题目：编程填空：数据库内的学生信息
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw9/4/
 *
 * 题目要求：
 * 补全 pair 的流输出和 MyMultimap，使其支持指定比较器、重复键、插入、查找、遍历、清空及 Set 批量修改同键元素；
 * 先通过主程序内置测试，再实现学生数据库的添加和查询。
 *
 * 输入：
 * 输入若干命令：A name score 添加学生；Q name 查询分数。姓名无空格且不重名，输入少于 200000 行。
 *
 * 输出：
 * 先输出主程序规定的四组容器测试结果和分隔线；每次查询输出分数，找不到时输出 Not Found。
 */

#include <iostream>
#include <string>
#include <map>
#include <iterator>
#include <algorithm>
using namespace std;

// 在此处补充你的代码
// 重载输出运算符，使得 pair 以 (key,value) 格式输出
template <typename K, typename V>
ostream& operator<<(ostream& os, const pair<K, V>& p) {
    os << "(" << p.first << "," << p.second << ")";
    return os;
}

// 自定义 multimap，默认按 key 降序
template <class Key, class T, class Compare = greater<Key> >
class MyMultimap {
private:
    multimap<Key, T, Compare> m;
public:
    // 迭代器类型
    typedef typename multimap<Key, T, Compare>::iterator iterator;
    typedef typename multimap<Key, T, Compare>::const_iterator const_iterator;

    iterator begin() { return m.begin(); }
    iterator end() { return m.end(); }
    const_iterator begin() const { return m.begin(); }
    const_iterator end() const { return m.end(); }

    void insert(pair<Key, T> p) {
        m.insert(p);
    }

    iterator find(const Key& k) {
        return m.find(k);
    }

    void clear() {
        m.clear();
    }

    void Set(const Key& k, const T& v) {
        pair<iterator, iterator> range = m.equal_range(k);
        for (iterator it = range.first; it != range.second; ++it) {
            it->second = v;   // 修改值（键保持不变）
        }
    }
};

// 以下为题目原有代码，无需修改
struct Student 
{
    string name;
    int score;
};
template <class T>
void Print(T first,T last) {
    for(;first!= last; ++ first)
        cout << * first << ",";
    cout << endl;
}
int main()
{
	
	Student s[] = { {"Tom",80},{"Jack",70},
					{"Jone",90},{"Tom",70},{"Alice",100} };
	
	MyMultimap<string,int> mp;
	for(int i = 0; i<5; ++ i)
		mp.insert(make_pair(s[i].name,s[i].score));
	Print(mp.begin(),mp.end()); //按姓名从大到小输出

	mp.Set("Tom",78); //把所有名为"Tom"的学生的成绩都设置为78
	Print(mp.begin(),mp.end());
	
	
	
	MyMultimap<int,string,less<int> > mp2;
	for(int i = 0; i<5; ++ i) 
		mp2.insert(make_pair(s[i].score,s[i].name));
	
	Print(mp2.begin(),mp2.end()); //按成绩从小到大输出
	mp2.Set(70,"Error");          //把所有成绩为70的学生，名字都改为"Error"
	Print(mp2.begin(),mp2.end());
	cout << "******" << endl;
	
	mp.clear();
	
	string name;
	string cmd;
	int score;		
	while(cin >> cmd ) {
		if( cmd == "A") {
			cin >> name >> score;
			if(mp.find(name) != mp.end() ) {
				cout << "erroe" << endl;
			}
			mp.insert(make_pair(name,score));
		}
		else if(cmd == "Q") {
			cin >> name;
			MyMultimap<string,int>::iterator p = mp.find(name);
			if( p!= mp.end()) {
				cout << p->second << endl;
			}
			else {
				cout << "Not Found" << endl; 
			}		
		}
	}
	return 0;
}
