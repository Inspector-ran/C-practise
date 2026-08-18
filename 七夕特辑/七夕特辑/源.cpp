#include <stdio.h>
#include <math.h>

int main() {
    float x, y;
    for (y = 1.5f; y > -1.5f; y -= 0.1f) {
        for (x = -1.5f; x < 1.5f; x += 0.05f) {
            float f = x * x + y * y - 1;
            if (f * f * f - x * x * y * y * y < 0) {
                printf("*");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("         七夕快乐！\n");
    printf("        予世间独一无二的你\n");
    return 0;
}