#include<iostream>
#include<cstdlib>
#include<ctime>
#include<windows.h>
using namespace std;
int main()
{
	//设置控制台为UTF-8
	system("chcp 65001 > nul");
	//设置随机数种子
	srand((unsigned int)time(NULL));
	//生成1~100间随机数字
	int target = rand() % 100 + 1;
	int guess;
	int count = 0;
	cout << "=====Number Boom=====\n";
	cout << "Guess From 1 To 100\n";
	while (true)
	{
		cout << "输入你猜测的数字";
		cin >> guess;
		count++;
		if (guess > target)
		{
			cout << "猜大啦\n";
		}
		else if (guess < target)
		{
			cout << "猜小啦\n";
		}
		else
		{
			cout << "恭喜过关\n";
			cout << "你一共猜了\n" << count << "次\n";
			break;
		}
	}
	system("pause");
	return 0;
}