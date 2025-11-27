#include <stdio.h>
#include <conio.h> 
#include <windows.h> 

#define WIDTH 40
#define HEIGHT 15

int ballX, ballY;
int ballDirX = 1, ballDirY = 1;
int paddleX;
int score = 0;

void gotoxy(int x, int y) 
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hideCursor() 
{
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void showStartScreen() 
{
    system("cls");
    gotoxy(WIDTH / 2 - 8, HEIGHT / 2 - 1);
    printf("== PONG GAME ==");
    gotoxy(WIDTH / 2 - 12, HEIGHT / 2 + 1);
    printf("Press ANY KEY to Start");
    
    _getch();
    system("cls");
}

void drawBorder() 
{
    for (int y = 0; y < HEIGHT; y++) 
    {
        for (int x = 0; x < WIDTH; x++) 
        {
            if (y == 0 || y == HEIGHT - 1) printf("#");
            else if (x == 0 || x == WIDTH - 1) printf("#");
            else printf(" ");
        }
        printf("\n");
    }
    gotoxy(0, HEIGHT);
    printf("Score: 0  (Press 'p' to Pause, 'q' to Quit)");
}

int main() 
{
    hideCursor();
    
    showStartScreen();

    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    paddleX = WIDTH / 2 - 3;

    drawBorder();

    char ch;
    int oldBallX, oldBallY, oldPaddleX;

    while (1) 
    {
        oldBallX = ballX;
        oldBallY = ballY;
        oldPaddleX = paddleX;

        gotoxy(oldBallX, oldBallY); printf(" ");
        gotoxy(oldPaddleX, HEIGHT - 2); printf("       ");

        if (_kbhit()) 
        {
            ch = _getch();
            if (ch == 'a' && paddleX > 1) paddleX -= 2;
            if (ch == 'd' && paddleX < WIDTH - 8) paddleX += 2;
            if (ch == 'q') break;

            if (ch == 'p') 
            {
                gotoxy(WIDTH / 2 - 3, HEIGHT / 2);
                printf("PAUSED"); 
                
                while(1) 
                {
                    char resumeKey = _getch(); 
                    if (resumeKey == 'p') break; 
                }

                gotoxy(WIDTH / 2 - 3, HEIGHT / 2);
                printf("      "); 
            }
        }

        ballX += ballDirX;
        ballY += ballDirY;

        if (ballX <= 1 || ballX >= WIDTH - 2) ballDirX = -ballDirX;
        if (ballY <= 1) ballDirY = -ballDirY;

        if (ballY == HEIGHT - 2 && ballX >= paddleX && ballX < paddleX + 7) 
        {
            ballDirY = -ballDirY;
            score++;
            gotoxy(7, HEIGHT);
            printf("%d", score);
        }

        if (ballY >= HEIGHT - 1) 
        {
            gotoxy(0, HEIGHT + 2);
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        gotoxy(ballX, ballY); printf("O");
        gotoxy(paddleX, HEIGHT - 2); printf("=======");

        Sleep(100);
    }

    getchar();
    return 0;
}