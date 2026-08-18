#include<stdio.h>
int main()
{
	int x;

	scanf_s("%d", &x);

	int f = 0;
	if (x < 0) {
		f = -1;
	}else {
		if (x == 0) {
			f = 0;
		}else {
				f = 2 * x;
			}
		}
		printf("%d\n", f);

			return 0;
	}