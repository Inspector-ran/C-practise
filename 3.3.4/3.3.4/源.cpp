#include<stdio.h>

int main() 
{
	int type;

	scanf_s("%d",&type);

	if (type == 1)
		printf("Hello!");

	else if (type == 2)
		printf("Good morning!");

	else if (type == 3)
		printf("Good afternoon.");

	else if (type == 4)
		printf("Goodbye.");

	else
		printf("Ah? Pardon.");
	return 0;
}
