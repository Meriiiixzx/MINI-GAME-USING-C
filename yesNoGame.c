#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <string.h>
#include <windows.h>

#define WIDTH 80
#define HEIGHT 22

// ─────────── Console Helpers ─────────── //
void sfgotoxy(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void dssetColorTo(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void rclrscr() {
    system("cls");
}

void sdrdrawBorder(int startX, int startY) {
    setColorTo(11);
    for (int x = startX; x < startX + WIDTH; x++) {
        gotoxy(x, startY); printf("\333");
        gotoxy(x, startY + HEIGHT - 1); printf("\333");
    }
    for (int y = startY; y < startY + HEIGHT; y++) {
        gotoxy(startX, y); printf("\333");
        gotoxy(startX + WIDTH - 1, y); printf("\333");
    }
    setColorTo(15);
}

void dsprintCentered(int startX, int startY, int line, const char *text, int color) {
    int len = strlen(text);
    int x = startX + (WIDTH - len) / 2;
    gotoxy(x, startY + line);
    setColorTo(color);
    printf("%s", text);
    setColorTo(15);
}

// ─────────── Game: YES or NO ─────────── //
typedef struct {
    char question[200];
    char answer; // 'Y' or 'N'
} YesNoQ;

void shuffleQuestions(YesNoQ arr[], int n) {
    for (int i = 0; i < 10; i++) { 
        for (int j = 0; j < n; j++) {
            int r = rand() % n;
            YesNoQ temp = arr[j];
            arr[j] = arr[r];
            arr[r] = temp;
        }
    }
}

void yesNoGame() {
    srand(time(NULL));

    // kuha current console size
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int consoleW, consoleH;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    consoleW = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    consoleH = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    int startX = (consoleW - WIDTH) / 2;
    int startY = (consoleH - HEIGHT) / 2;

    YesNoQ questions[20] = {
        {"Zero is an even number. (Y/N)", 'Y'},
        {"Salt water is heavier than fresh water. (Y/N)", 'Y'},
        {"A square is always a rectangle. (Y/N)", 'Y'},
        {"All rectangles are squares. (Y/N)", 'N'},
        {"The number 1 is a prime number. (Y/N)", 'N'},
        {"An empty set has no elements. (Y/N)", 'Y'},
        {"Negative numbers are less than zero. (Y/N)", 'Y'},
        {"Every odd number is divisible by 2. (Y/N)", 'N'},
        {"Parallel lines never meet. (Y/N)", 'Y'},
        {"Triangles always have 4 sides. (Y/N)", 'N'},
        {"The opposite of false is true. (Y/N)", 'Y'},
        {"Pi is a rational number. (Y/N)", 'N'},
        {"Two even numbers added together is always even. (Y/N)", 'Y'},
        {"The sum of angles in a triangle is 180 degrees. (Y/N)", 'Y'},
        {"Infinity is a number you can reach. (Y/N)", 'N'},
        {"Odd x Odd = Even. (Y/N)", 'N'},
        {"Light travels faster than sound. (Y/N)", 'Y'},
        {"All squares are rhombuses. (Y/N)", 'Y'},
        {"The opposite of north is south. (Y/N)", 'Y'},
        {"The set of natural numbers includes negative numbers. (Y/N)", 'N'}
    };

    shuffleQuestions(questions, 20);

    int playerScore = 0, compScore = 0;
    char playerName[50];

    clrscr();
    sdrdrawBorder(startX, startY);
    printCentered(startX, startY, 5, "\333\333\333 |  YES OR NO GAME | \333\333\333", 14);
    printCentered(startX, startY, 7, "Enter your name: ", 11);
    gotoxy(startX + WIDTH/2 - 10, startY + 9);
    setColorTo(10);
    fgets(playerName, sizeof(playerName), stdin);
    playerName[strcspn(playerName, "\n")] = 0;
    setColorTo(15);

    for (int round = 0; round < 10; round++) {
        clrscr();
        ssdrawBorder(startX, startY);
        char roundLabel[50];
        sprintf(roundLabel, "Round %d / 10", round + 1);
        printCentered(startX, startY, 2, roundLabel, 14);

        printCentered(startX, startY, 5, questions[round].question, 11);
        gotoxy(startX + WIDTH/2 - 10, startY + 7);
        char ans = toupper(getch());

        char compAns = (rand() % 2 == 0) ? 'Y' : 'N';

        int playerCorrect = (ans == questions[round].answer);
        int compCorrect = (compAns == questions[round].answer);

        if (playerCorrect) playerScore++;
        if (compCorrect) compScore++;

        char result[120];
        sprintf(result, "You: %c | CPU: %c | Correct: %c",
                ans, compAns, questions[round].answer);
        printCentered(startX, startY, 10, result, playerCorrect ? 10 : 12);

        char scoreBoard[80];
        sprintf(scoreBoard, "Score => %s: %d | CPU: %d", playerName, playerScore, compScore);
        printCentered(startX, startY, HEIGHT-5, scoreBoard, 11);

        printCentered(startX, startY, HEIGHT-3, "Press any key for next round...", 14);
        getch();
    }

    // Final result
    clrscr();
    ssdrawBorder(startX, startY);
    char finalResult[100];
    if (playerScore > compScore)
        sprintf(finalResult, "\333\333\333 | Congratulations %s! You won the game!  \333\333\333", playerName);
    else if (playerScore < compScore)
        sprintf(finalResult, " Sorry %s! CPU won the game.", playerName);
    else
        sprintf(finalResult, " It's a tie! Well played %s!", playerName);

    printCentered(startX, startY, HEIGHT/2, finalResult, 14);
    char finalScore[50];
    sprintf(finalScore, "Final Score => %s: %d | CPU: %d", playerName, playerScore, compScore);
    printCentered(startX, startY, HEIGHT/2 + 2, finalScore, 11);
    printCentered(startX, startY, HEIGHT-3, "Press any key to continue...", 11);
    getch();
}

//int main() {
    //yesNoGame();
   // return 0;
//}
