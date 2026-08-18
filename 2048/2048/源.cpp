#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <string.h>aw
#define SIZE 4
int map[SIZE][SIZE];

// 函数前置声明
void AddRandNum();
void InitMap();
void PrintMap();
int HasEmpty();
int IsWin();
int IsGameOver();
int MoveLeft();
void FlipLR();
void Transpose();
int MoveRight();
int MoveUp();
int MoveDown();

// 随机在空白格生成2或4
void AddRandNum()
{
    int x, y;
    do
    {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (map[x][y] != 0);
    map[x][y] = rand() % 10 == 0 ? 4 : 2;
}

// 初始化地图
void InitMap()
{
    memset(map, 0, sizeof(map));
    srand((unsigned)time(NULL));
    AddRandNum();
    AddRandNum();
}

// 打印地图界面
void PrintMap()
{
    system("cls");
    printf("===== 2048 游戏 =====\n");
    printf("操作：W上、 S下、 A左、 D右、  M退出\n\n");
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (map[i][j] == 0)
                printf("____  ");
            else
                printf("%4d  ", map[i][j]);
        }
        printf("\n\n");
    }
}

// 判断是否存在空白格子
int HasEmpty()
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (map[i][j] == 0)
                return 1;
    return 0;
}

// 判断游戏胜利（出现2048）
int IsWin()
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (map[i][j] == 2048)
                return 1;
    return 0;
}

// 判断游戏结束（无空格且相邻数字不能合并）
int IsGameOver()
{
    if (HasEmpty()) return 0;
    // 横向检测
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE - 1; j++)
            if (map[i][j] == map[i][j + 1])
                return 0;
    // 纵向检测
    for (int j = 0; j < SIZE; j++)
        for (int i = 0; i < SIZE - 1; i++)
            if (map[i][j] == map[i + 1][j])
                return 0;
    return 1;
}

// 左移逻辑
int MoveLeft()
{
    int flag = 0;
    for (int i = 0; i < SIZE; i++)
    {
        // 压缩非零数字到左侧
        for (int j = 0; j < SIZE - 1; j++)
        {
            if (map[i][j] == 0)
            {
                for (int k = j + 1; k < SIZE; k++)
                {
                    if (map[i][k] != 0)
                    {
                        map[i][j] = map[i][k];
                        map[i][k] = 0;
                        flag = 1;
                        break;
                    }
                }
            }
        }
        // 相邻相同数字合并
        for (int j = 0; j < SIZE - 1; j++)
        {
            if (map[i][j] != 0 && map[i][j] == map[i][j + 1])
            {
                map[i][j] *= 2;
                map[i][j + 1] = 0;
                flag = 1;
            }
        }
        // 合并后再次压缩
        for (int j = 0; j < SIZE - 1; j++)
        {
            if (map[i][j] == 0)
            {
                for (int k = j + 1; k < SIZE; k++)
                {
                    if (map[i][k] != 0)
                    {
                        map[i][j] = map[i][k];
                        map[i][k] = 0;
                        break;
                    }
                }
            }
        }
    }
    return flag;
}

// 矩阵左右翻转
void FlipLR()
{
    for (int i = 0; i < SIZE; i++)
    {
        int t1 = map[i][0], t2 = map[i][1];
        map[i][0] = map[i][3];
        map[i][1] = map[i][2];
        map[i][2] = t2;
        map[i][3] = t1;
    }
}

// 矩阵转置
void Transpose()
{
    int temp[SIZE][SIZE];
    memcpy(temp, map, sizeof(map));
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            map[i][j] = temp[j][i];
}

// 右移
int MoveRight()
{
    FlipLR();
    int res = MoveLeft();
    FlipLR();
    return res;
}

// 上移
int MoveUp()
{
    Transpose();
    int res = MoveLeft();
    Transpose();
    return res;
}

// 下移
int MoveDown()
{
    Transpose();
    FlipLR();
    int res = MoveLeft();
    FlipLR();
    Transpose();
    return res;
}

int main()
{
    InitMap();
    char op;
    while (1)
    {
        PrintMap();
        if (IsWin())
        {
            printf("\n🎉 恭喜！合成2048，游戏胜利！\n");
            break;
        }
        if (IsGameOver())
        {
            printf("\n💥 无法移动，游戏结束！\n");
            break;
        }
        printf("\n请输入移动方向：");
        op = _getch();
        int moveFlag = 0;
        switch (op)
        {
        case 'w': case 'W': moveFlag = MoveUp(); break;
        case 's': case 'S': moveFlag = MoveDown(); break;
        case 'a': case 'A': moveFlag = MoveLeft(); break;
        case 'd': case 'D': moveFlag = MoveRight(); break;
        case 'm': case 'M': printf("退出游戏\n"); return 0;
        default: continue;
        }
        if (moveFlag && HasEmpty())
            AddRandNum();
    }
    system("pause");
    return 0;
}