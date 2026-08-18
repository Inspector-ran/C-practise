#include<windows.h>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define COL_COUNT 90
#define ROW_COUNT 28

int dropHead[COL_COUNT];
int dropSpeed[COL_COUNT];
int trailLen[COL_COUNT];
// 标记当前列是否存在雨滴：1=有雨滴，0=空白列
int isRainCol[COL_COUNT];

wchar_t matrixChars[] = L"零一二三四五六七八九十天地人日月山河春夏秋冬甲乙丙丁子丑寅卯0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
int charTotal = sizeof(matrixChars) / sizeof(wchar_t);

void setColor(int color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void gotoxy(int x, int y)
{
    COORD pos = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

wchar_t getRandChar()
{
    return matrixChars[rand() % charTotal];
}

int main(void)
{
    SetConsoleOutputCP(65001);
    srand((unsigned)time(NULL));

    // 初始化列：随机只给 40% 的列分配雨滴，剩下60列为空白，拉开间距
    for (int i = 0; i < COL_COUNT; i++)
    {
        // rand%10 < 4 → 40%概率生成雨滴，数值越小越稀疏（比如<3就是30%）
        isRainCol[i] = (rand() % 10) < 4;
        if (isRainCol[i])
        {
            dropHead[i] = rand() % ROW_COUNT;
            dropSpeed[i] = rand() % 2 + 1;
            trailLen[i] = rand() % 6 + 4; // 缩短拖尾长度，进一步减少拥挤
        }
    }

    CONSOLE_CURSOR_INFO cursor = { 1, FALSE };
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
    system("mode con cols=90 lines=28");
    system("color 0");

    while (1)
    {
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;

        for (int col = 0; col < COL_COUNT; col++)
        {
            // 当前列没有雨滴 → 跳过绘制，保持空白
            if (!isRainCol[col])
                continue;

            int headY = dropHead[col];
            int len = trailLen[col];

            // 擦除本列旧字符，解决底部残留
            setColor(0);
            for (int y = 0;y < ROW_COUNT;y++)
            {
                gotoxy(col, y);
                putwchar(L' ');
            }

            // 绘制雨滴头部亮绿
            setColor(10);
            gotoxy(col, headY);
            putwchar(getRandChar());

            // 渐变拖尾
            for (int i = 1; i <= len; i++)
            {
                int y = headY - i;
                if (y < 0) break;
                int fadeColor = (i < 2) ? 10 : (i < 4) ? 2 : 3;
                setColor(fadeColor);
                gotoxy(col, y);
                putwchar(getRandChar());
            }

            dropHead[col] += dropSpeed[col];

            // 雨滴落到底部后：本列雨滴消失，随机隔几帧重新生成雨滴
            if (dropHead[col] >= ROW_COUNT)
            {
                isRainCol[col] = 0; // 当前列雨滴消失
                dropHead[col] = 0;
                trailLen[col] = rand() % 6 + 4;
                dropSpeed[col] = rand() % 2 + 1;
            }

            // 空白列随机重新长出雨滴，保证画面持续有雨、不会全空
            if (!isRainCol[col] && rand() % 80 == 0)
            {
                isRainCol[col] = 1;
                dropHead[col] = 0;
            }
        }
        Sleep(40); // 稍微放慢下落速度，视觉更舒展
    }

    // 退出恢复控制台
    setColor(7);
    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
    gotoxy(0, ROW_COUNT);
    printf("字符雨程序已关闭\n");
    return 0;
}