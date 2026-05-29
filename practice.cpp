
#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <stdbool.h>
#include <time.h>

// ======================= Utility Functions =======================
void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

int wherex() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.dwCursorPosition.X;
}

int wherey() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.dwCursorPosition.Y;
}

void hideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    GetConsoleCursorInfo(hOut, &cci);
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cci);
}

void clearScreen() {
    COORD topLeft = {0, 0};
    DWORD written, length;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    GetConsoleScreenBufferInfo(hOut, &csbi);
    length = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(hOut, ' ', length, topLeft, &written);
    FillConsoleOutputAttribute(hOut, csbi.wAttributes, length, topLeft, &written);
    SetConsoleCursorPosition(hOut, topLeft);
}

// ======================= Border =======================
void drawBorder(int width, int height) {
    for (int x = 0; x <= width; x++) {
        gotoxy(x, 0); printf("#");
        gotoxy(x, height); printf("#");
    }
    for (int y = 0; y <= height; y++) {
        gotoxy(0, y); printf("#");
        gotoxy(width, y); printf("#");
    }
}

// ======================= Trick Mind Game =======================
void trickMind() {
    clearScreen();
    drawBorder(60, 20);

    gotoxy(2, 2);
    printf("Welcome to Trick Mind!");
    gotoxy(2, 4);
    printf("Press the correct key to win...");
    gotoxy(2, 6);
    printf("Press 'X' when you're ready!");

    char ch;
    do {
        ch = getch();
    } while (ch != 'x' && ch != 'X');

    clearScreen();
    drawBorder(60, 20);

    gotoxy(2, 2);
    printf("Now the trick... press the opposite of what you see!");
    gotoxy(2, 4);
    printf("If it says LEFT, press RIGHT. If it says UP, press DOWN.");

    srand(time(NULL));
    char *words[] = {"LEFT", "RIGHT", "UP", "DOWN"};
    char correctKey;
    int round = 1, score = 0;

    while (round <= 5) {
        int idx = rand() % 4;
        gotoxy(2, 6);
        printf("Round %d: %s   ", round, words[idx]);

        if (idx == 0) correctKey = 77; // LEFT → RIGHT arrow
        if (idx == 1) correctKey = 75; // RIGHT → LEFT arrow
        if (idx == 2) correctKey = 80; // UP → DOWN arrow
        if (idx == 3) correctKey = 72; // DOWN → UP arrow

        char key = getch();
        if (key == correctKey) {
            score++;
            gotoxy(2, 8); printf("Correct!     ");
        } else {
            gotoxy(2, 8); printf("Wrong!       ");
        }
        round++;
        Sleep(800);
    }

    gotoxy(2, 10);
    printf("Game Over! Final Score: %d/5", score);
    gotoxy(2, 12);
    printf("Press any key to return...");
    getch();
}

// ======================= Main =======================
int main() {
    hideCursor();
    clearScreen();

    drawBorder(60, 20);
    gotoxy(2, 2); printf("Mini Game Collection");
    gotoxy(2, 4); printf("1. Trick Mind Game");
    gotoxy(2, 5); printf("2. Exit");

    gotoxy(2, 7); printf("Choose: ");
    char choice = getch();

    if (choice == '1') {
        trickMind();
    } else {
        clearScreen();
        printf("Goodbye!");
    }

    return 0;
}
