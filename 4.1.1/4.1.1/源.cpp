#include<stdio.h>
int main()
{
	int x = 0;
	int n = 1;
	scanf_s("%d", &x);
	if (x > 999) {
		n = 4;
	}
	else if (99 < x ) {
		n = 3;
	}
	else if (9 < x) {
		n = 2;
	}
	else if (0 < x ) {
		n = 1;
	}
	printf("%d\n", n);

	return 0;
}