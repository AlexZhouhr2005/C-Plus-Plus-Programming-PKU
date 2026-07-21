/*
 * 题目：编程填空：统计动物数量
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw3/3/
 *
 * 题目要求：
 * 补全 Animal、Dog、Cat，利用静态计数成员和虚析构函数，自动维护当前动物总数以及狗、猫的数量。
 *
 * 输入：
 * 无。
 *
 * 输出：
 * 在创建和删除对象的四个时刻，按主程序格式输出动物、狗和猫的当前数量。
 */

#include <iostream>
using namespace std;
class Animal{
public:
	static int number;
	Animal(){
		number++;
	}
	virtual ~Animal(){number--;}
};
int Animal::number = 0;
class Dog:public Animal{
public:
	static int number;
	Dog(){number++;
	}
	~Dog(){number--;}
};
int Dog::number = 0;

class Cat : public Animal {
public:
    static int number;
    Cat() { number++; }
    ~Cat() { number--; }
};
int Cat::number = 0;
void print() {
	cout << Animal::number << " animals in the zoo, " << Dog::number << " of them are dogs, " << Cat::number << " of them are cats" << endl;
}

int main() {
	print();
	Dog d1, d2;
	Cat c1;
	print();
	Dog* d3 = new Dog();
	Animal* c2 = new Cat;
	Cat* c3 = new Cat;
	print();
	delete c3;
	delete c2;
	delete d3;
	print();
}
