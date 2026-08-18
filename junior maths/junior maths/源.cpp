#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

// 生成负次方表达式
void getNegPower(char* expr, double* val)
{
    int baseArr[] = { 2, 3, 4, 5, 6, 10 };
    int base = baseArr[rand() % 6];
    int exp = rand() % 2 ? -1 : -2;
    sprintf(expr, "%d^%d", base, exp);
    *val = pow(base, exp);
}

// 生成绝对值
void getAbs(char* expr, double* val)
{
    int num = rand() % 25 - 12;
    sprintf(expr, "|%d|", num);
    *val = fabs(num);
}

// 生成普通整数
double getNormalNum(char* buf)
{
    int n = rand() % 17 - 8;
    sprintf(buf, "%d", n);
    return (double)n;
}

// 生成带括号小算式
void getBracketExpr(char* expr, double* val)
{
    char e1[64], e2[64];
    double v1, v2;
    int opIdx = rand() % 4;
    char op[4];

    int t1 = rand() % 3;
    if (t1 == 0) getAbs(e1, &v1);
    else if (t1 == 1) getNegPower(e1, &v1);
    else v1 = getNormalNum(e1);

    int t2 = rand() % 3;
    if (t2 == 0) getAbs(e2, &v2);
    else if (t2 == 1) getNegPower(e2, &v2);
    else v2 = getNormalNum(e2);

    switch (opIdx)
    {
    case 0: strcpy(op, "+"); *val = v1 + v2; break;
    case 1: strcpy(op, "-"); *val = v1 - v2; break;
    case 2: strcpy(op, "×"); *val = v1 * v2; break;
    case 3:
    {
        int tryTimes = 0;
        while (fabs(v2) < 1e-6 && tryTimes < 3)
        {
            v2 = getNormalNum(e2);
            tryTimes++;
        }
        strcpy(op, "÷");
        *val = v1 / v2;
        break;
    }
    }
    sprintf(expr, "(%s%s%s)", e1, op, e2);
}

// 生成一道混合计算题
void makeCalcQuestion()
{
    char totalStr[512] = { 0 };
    int itemCount = rand() % 3 + 3;
    int isFirst = 1;

    for (int i = 0; i < itemCount; i++)
    {
        char itemBuf[128];
        double itemVal;
        int type = rand() % 4;

        if (type == 0)
            getAbs(itemBuf, &itemVal);
        else if (type == 1)
            getNegPower(itemBuf, &itemVal);
        else if (type == 2)
            itemVal = getNormalNum(itemBuf);
        else
            getBracketExpr(itemBuf, &itemVal);

        if (isFirst)
        {
            strcat(totalStr, itemBuf);
            isFirst = 0;
        }
        else
        {
            char op[4];
            int opr = rand() % 4;
            switch (opr)
            {
            case 0: strcpy(op, "+"); break;
            case 1: strcpy(op, "-"); break;
            case 2: strcpy(op, "×"); break;
            case 3: strcpy(op, "÷"); break;
            }
            strcat(totalStr, op);
            strcat(totalStr, itemBuf);
        }
    }
    printf("【计算题】计算：%s = ?\n", totalStr);
}

// 生成新定义题目
void makeNewDefineQuestion()
{
    int a = rand() % 21 - 10;
    int bArr[] = { 2, 4, 5, 10 };
    int b = bArr[rand() % 4];

    printf("【新定义】规定新运算：a★b = |a - b| + b^(-1)\n");
    printf("求 %d★%d 的计算结果\n", a, b);
}

int main(void)
{
    char ch;
    int count = 1;
    srand((unsigned)time(NULL));

    puts("========初一数学练习题（回车键获取下一题，关闭窗口退出）========");
    puts("按下回车键获取第一道题目\n");

    while (1)
    {
        // 等待任意按键回车
        while ((ch = getchar()) != '\n');

        printf("\n————第%d题————\n", count++);
        // 2/3概率计算题，1/3新定义
        if (rand() % 3 != 0)
        {
            makeCalcQuestion();
        }
        else
        {
            makeNewDefineQuestion();
        }
        printf("按下回车键继续下一题......\n");
    }
    return 0;
}