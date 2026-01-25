#include<iostream>
//学习类型别名
//1.类型别名关键词
//1.1typedef:
typedef int int_set;//设置int类型的别名为int_set，此时int_set就等价于int；
int A = 10;
int_set B = 20;//等价于int B = 20;
//1.2using
using int_set2 = int;//设置int类型的别名为int_set2，此时int_set2就等价于int；
int C = 30;
int D = 40;//等价于int D = 40;
//2.类型别名的注意事项
typedef char* pstring;//设置char*类型的别名为pstring
const pstring cstr = 0;//等价于const char* cstr = 0;
const pstring* ps;//等价于const char** ps,但不是char* const* ps;
//2.1证明
char text = 'a';
const pstring p1 = &text;
const pstring* p2 = &p1;
/*const char** p3 = &p1;*///报错，不能将const char**类型的变量赋值给const pstring*类型的变量，证明编译器认为它们是不同的类型
pstring p4 = &text;
char** p5 = &p4;//正确，编译器认为它们是相同的类型
int main() {
	std::cout << *p1 << std::endl << *p4 << std::endl << **p5 << std::endl;//输出a三次
}
//3.总结
//3.1typedef和using都可以用来设置类型别名，二者没有本质区别
/*3.2在使用类型别名时要注意其本质，避免出现理解偏差，声明语句中用到pstring时，
其基本数据类型是指针，可是用char*重写后基本数据类型是char，*成为了声明符的一部分，导致const修饰对象不同*/