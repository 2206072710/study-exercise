//getline函数的学习
#include<iostream>
#include<string>
using std::getline;
using std::cin;
using std::cout;
using std::string;
using std::endl;
//1.getline的作用：与cin类似，但getline可以读取包含空格的字符串，cin遇到空格就会停止读取。
void text1() {
	string str;
	cin >> str; //输入“我 喜 欢”,cin遇到空格就停止读取
	cout << "使用cin读取的字符串为：" << str << endl;//只输出“我”
}
void text2() {
	string str;
	getline(cin, str); //输入“我 喜 欢”,getline会读取整行，包括空格
	cout << "使用getline读取的字符串为：" << str << endl;//输出“我 喜 欢”
}
//2.getline的用法：getline(输入流对象,字符串对象,结束符)
void text3() {
	string str;
	cout << "请输入一行文本，以逗号结束：" << endl;
	getline(cin, str, ','); //以逗号作为结束符，逗号为英文逗号，中文逗号无法作为结束符
	cout << "读取的字符串为：" << str << endl;
}
/*3.注意事项：使用getline后，如果需要继续使用cin读取数据，可能会出现问题，
因为getline会读取换行符，导致cin读取失败。同样在使用getline前，如果之前使用cin读取过数据，也留下换行符，
影响getline的读取。需要使用cin.ignore()来忽略换行符*/
void text4() {
	string str1, str2;
	cout << "请输入一个单词：" << endl;
	cin >> str1; //读取一个单词
	cin.ignore(); //忽略换行符
	cout << "请输入一行文本：" << endl;
	getline(cin, str2); //读取整行文本
	cout << "单词为：" << str1 << endl;
	cout << "整行文本为：" << str2 << endl;
}
void text5() {
	string str1, str2;
	cout << "请输入一行文本：" << endl;
	getline(cin, str1); //读取整行文本
	cout << "请输入一个单词：" << endl;
	cin >> str2; //读取一个单词
	cout << "整行文本为：" << str1 << endl;
	cout << "单词为：" << str2 << endl;
}

int main() {
	//text1();
	//text2();
	text3();
	//text4();
	//text5();
	return 0;
}