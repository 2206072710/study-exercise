//类型说明符与类型指示符的学习
//1.类型说明符auto
#include <iostream>
int A = 10;
auto B = A;//根据等号右侧的类型自动推导出等号左侧的类型为整型；
int* P = &A;
int* const P1 = &A;//注意const应该放在*后面，表示指针常量，否则表示常量指针
const int* P2 = &A;
const int* const P3 = &A;
int M = 100;
auto C = P;//根据等号右侧的类型自动推导出等号左侧的类型为int*
auto D = P1;//根据等号右侧的类型自动推导出等号左侧的类型为int*
auto E = P2;//根据等号右侧的类型自动推导出等号左侧的类型为const int*
auto F = P3;//根据等号右侧的类型自动推导出等号左侧的类型为const int*
//类型说明符在推导指针时会忽略顶层的const属性
void text1() {
	*C = 20;
	*D = 30;
	/*P1 = &M;*/ //错误，P1是int* const类型，不能修改指针的指向
	D = &M;//D忽略了顶层的const属性，可以修改指针的指向
	//*E = 40; //错误，E是const int*类型，不能通过它修改所指向的值
	F = &M;//F忽略了顶层的const属性，可以修改指针的指向
	//*F = 40; //错误，E是const int*类型，不能通过它修改所指向的值
	//通过在auto前添加const可以保留顶层的const属性
	const auto G = P1;//根据等号右侧的类型自动推导出等号左侧的类型为int* const
	/*G = &M;*/ //错误，G是int* const类型，不能修改指针的指向
}
//2.类型指示符decltype

void text2() {
	decltype(A) H; //H的类型与A相同，为int类型,根据括号内变量或表达式的类型来推导出新的类型
	//当括号内是一个变量时，decltype推导出的类型与该变量的类型完全相同，不忽略顶层的const属性
	decltype(P2) I; //I的类型与P1相同，为const int* 类型
	/*I = &M;*///I是int* const类型，不能修改指针的指向
}
//当括号内是一个引用或者表达式或者函数调用时，decltype推导出的类型是一个引用，引用必须初始化

void text3() {
	/*decltype(*P2) J ;*///错误，P2是const int*类型，*P2是const int类型，J的类型为const int&，J必须初始化
	decltype((A)) K=A;//K的类型为int&，因为(A)是一个表达式，K必须初始化
	decltype((10)) L=5;
	decltype((P1)) Y = P1;//Y的类型为int* const &，因为(P1)是一个表达式，M必须初始化
	
}
int main() {
	std::cout << "Hello World!\n";
}