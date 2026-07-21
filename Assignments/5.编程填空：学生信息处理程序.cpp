/*
 * 题目：编程填空：学生信息处理程序
 * OJ：http://cxsjsxmooc.openjudge.cn/2018t3springw2/001/
 *
 * 题目要求：
 * 补全 Student 类。所有数据成员必须是 private；读取一行逗号分隔的学生资料，计算四个学年成绩的平均值并按指定格式输出。
 *
 * 输入：
 * 一行：姓名,年龄,学号,第一学年成绩,第二学年成绩,第三学年成绩,第四学年成绩。姓名可含空格但两端无空格。
 *
 * 输出：
 * 一行：姓名,年龄,学号,四年平均成绩，各字段用逗号分隔。
 */

#include <iostream>
#include <string>
#include <cstdio>
#include <cstring>
#include <sstream>
#include <cstdlib>
using namespace std;

class Student {
private:
	string name;
	int age;
	int id;
	int score[4];
	double average;
public:
	void input()
	{ string line;
        getline(cin, line);
        stringstream ss(line);
        string token;
        // 姓名
        getline(ss, name, ',');
        // 年龄
        getline(ss, token, ',');
        age = atoi(token.c_str());
        // 学号
        getline(ss, token, ',');
        id = atoi(token.c_str());
        // 四个成绩
        for (int i = 0; i < 4; i++) {
            getline(ss, token, ',');
            score[i] = atoi(token.c_str());
		}
    }
		
	void calculate(){
		int sum=0;
		for(int i=0;i<4;i++)
		sum+=score[i];
		average=sum/4.0;
	}
	void output(){
		cout<<name<<","<<age<<","<<id<<","<<average<<endl;	}


};

int main() {
	Student student;        // 定义类的对象
	student.input();        // 输入数据
	student.calculate();    // 计算平均成绩
	student.output();       // 输出数据
}
