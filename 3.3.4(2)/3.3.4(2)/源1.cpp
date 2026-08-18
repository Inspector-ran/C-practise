#include<stdio.h>

int main()
{
	int type;

	scanf_s("%d", &type);

	switch (type) {
	case 1:
		printf("Hello");
		break;
	case 2:
		printf("Good morning");
		break;
	case 3:
		printf("Good afternoon");
		break;
	case 4:
		printf("Goodbye");
		break;
default:
		printf("Ah? Pardon?");
		break;
	}

	return 0;
}
