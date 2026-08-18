#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

#define WIDTH 15
#define HEIGHT 20

// 游戏场地二维数组
int gameMap[HEIGHT][WIDTH];
// 【7种方块类型 × 4个旋转方向 × 4行 × 4列】四维数组，维度绝对正确
int block[7][4][4][4] = {
    {{1,1,1,1},{0,0,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,1,0},{0,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}
};

int bx = WIDTH / 2, by = 0;
int type = 0, dir = 0;

// 控制台光标跳转，消除刷屏闪烁
void gotoxy(int x, int y) {
    COORD c;
    c.X = x;c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// 碰撞合法性检测
int check(int x, int y, int d) {
    for (int i = 0;i < 4;i++)
        for (int j = 0;j < 4;j++)
            if (block[type][d][i][j] != 0)
                if (x + j < 0 || x + j >= WIDTH || y + i >= HEIGHT || gameMap[y + i][x + j])
                    return 0;
    return 1;
}

// 消除满行逻辑
void clearLine() {
    for (int i = HEIGHT - 1;i > 0;i--) {
        int full = 1;
        for (int j = 0;j < WIDTH;j++)
            if (gameMap[i][j] == 0) { full = 0;break; }
        if (full) {
            for (int k = i;k > 0;k--)
                for (int j = 0;j < WIDTH;j++)
                    gameMap[k][j] = gameMap[k - 1][j];
            i++;
        }
    }
}

// 画面绘制
void draw() {
    gotoxy(0, 0);
    for (int i = 0;i < HEIGHT;i++) {
        for (int j = 0;j < WIDTH;j++) {
            int flag = 0;
            for (int a = 0;a < 4;a++)
                for (int b = 0;b < 4;b++)
                    if (i == by + a && j == bx + b && block[type][dir][a][b] == 1)
                        flag = 1;

            if (flag)printf("■");
            else if (gameMap[i][j])printf("□");
            else printf("  ");
        }
        printf("\n");
    }
}

// 方块自动下落
void drop() {
    if (check(bx, by + 1, dir))by++;
    else {
        for (int i = 0;i < 4;i++)
            for (int j = 0;j < 4;j++)
                if (block[type][dir][i][j] == 1)
                    gameMap[by + i][bx + j] = 1;
        clearLine();
        bx = WIDTH / 2;by = 0;
        type = rand() % 7;
        dir = 0;
        if (!check(bx, by, dir)) {
            printf("\n===== 游戏结束 =====\n");
            system("pause");
            exit(0);
        }
    }
}

int main() {
    while (1) {
        draw();
        if (_kbhit()) {
            switch (_getch()) {
            case 'a':if (check(bx - 1, by, dir))bx--;break;
            case 'd':if (check(bx + 1, by, dir))bx++;break;
            case 's':drop();break;
            case 'w':
                int nd = (dir + 1) % 4;
                if (check(bx, by, nd))dir = nd;
                break;
            }
        }
        Sleep(300);
        drop();
    }
}