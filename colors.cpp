#include<iostream>
#include<fstream>
#include<string>
#include<windows.h>
using namespace std;
void color(int c)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void ok(string m)
{
	color(10); cout << m << endl;
	color(7);
}
void error(string m)
{
	color(12);
	cout << m << endl; color(7);
}
void title(string m)
{
	color(11);
	cout << "\n===== " << m << " =====\n";
	color(7);
}
int main()
{
	title("Color Test");
	ok(" success message");
	error(" error message");
	color(14);
	cout << "Yellow " << endl;
	color(7);
	cout << " normal" << endl;
	return 0;
}
