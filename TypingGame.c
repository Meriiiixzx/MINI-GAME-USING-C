#include "CC1202Header.h"  // use your custom header
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 22
#define MARGIN 4   // padding para hindi lumampas text

// Get console size
void getConsoleSize(int *cols, int *rows) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    *cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    *rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

// Draw centered border
void drawBorderr(int startX, int startY) {
    setColorTo(11); // Cyan border
    for (int i = 0; i < WIDTH; i++) {
        gotoxy(startX + i, startY); printf("\333");
        gotoxy(startX + i, startY + HEIGHT - 1); printf("\333");
    }
    for (int i = 0; i < HEIGHT; i++) {
        gotoxy(startX, startY + i); printf("\333");
        gotoxy(startX + WIDTH - 1, startY + i); printf("\333");
    }
    setColorTo(15); // White reset
}

// Safe print inside border (auto-center)
void printCentered(int startX, int startY, int line, char *text, int color) {
    int textLen = strlen(text);
    int posX = startX + (WIDTH - textLen) / 2;
    if (posX < startX + MARGIN) posX = startX + MARGIN;
    if (posX + textLen > startX + WIDTH - MARGIN)
        posX = startX + WIDTH - MARGIN - textLen;
    gotoxy(posX, startY + line);
    setColorTo(color);
    printf("%s", text);
    setColorTo(15);
}

// Typing Game
void typingGame() {
    int consoleW, consoleH;
    getConsoleSize(&consoleW, &consoleH);

    int startX = (consoleW - WIDTH) / 2;
    int startY = (consoleH - HEIGHT) / 2;

    char choice;
    do {
        // === Splash Screen ===
        clrscr();
        drawBorderr(startX, startY);

        printCentered(startX, startY, 2, "??? WELCOME TO THE TYPING SPEED GAME ???", 14);
        printCentered(startX, startY, 4, "Test your typing speed and accuracy.", 10);
        printCentered(startX, startY, 6, "You will type 5 random sentences correctly.", 10);
        printCentered(startX, startY, 8, "Your score and time will be recorded.", 10);
        printCentered(startX, startY, 11, "Play game? (Y/N): ", 14);

        choice = toupper(getch());
        if (choice == 'N') {
            clrscr();
            return;
        }

        // === Sentences ===
        char *sentences[10] = {
            "The quick brown fox jumps over the lazy dog",
            "Typing games help improve speed",
            "Programming in C is fun and challenging",
            "Practice makes perfect in coding and typing",
            "Always keep learning and improving your skills",
            "Never give up even when code gets tough",
            "Clean code is easy to read and maintain",
            "Typing fast requires practice every day",
            "Accuracy is more important than speed",
            "Dream big work hard stay focused"
        };

        char name[50];
        clrscr();
        drawBorderr(startX, startY);

        printCentered(startX, startY, HEIGHT/2 - 2, "Enter your name: ", 14);
        gotoxy(startX + WIDTH/2 - 10, startY + HEIGHT/2);
        setColorTo(11);
        gets(name);
        setColorTo(15);

        srand(time(NULL));
        int used[10] = {0};
        int score = 0;
        int correct[5] = {0}; // track correct/wrong
        double times[5] = {0};
        clock_t totalStart = clock();

        for (int round = 0; round < 5; round++) {
            int index;
            do {
                index = rand() % 10;
            } while (used[index]);
            used[index] = 1;

            char input[200];
            clrscr();
            drawBorderr(startX, startY);

            char label[50];
            sprintf(label, "Sentence %d:", round+1);
            printCentered(startX, startY, 3, label, 14);
            printCentered(startX, startY, 5, sentences[index], 11);

            // Type Here
            gotoxy(startX + MARGIN, startY + 8);
            setColorTo(14); printf("Type here: ");
            setColorTo(15);

            clock_t sStart = clock();
            
            // ? Require input before continuing
            do {
                gotoxy(startX + MARGIN + 11, startY + 8);
                fflush(stdin);
                gets(input);
            } while (strlen(input) == 0); 

            clock_t sEnd = clock();
            times[round] = (double)(sEnd - sStart) / CLOCKS_PER_SEC;

            if (strcmp(input, sentences[index]) == 0) {
                score++;
                correct[round] = 1; 
            } else {
                correct[round] = 0;
            }
        }

        clock_t totalEnd = clock();
        double totalTime = (double)(totalEnd - totalStart) / CLOCKS_PER_SEC;

        // === Results ===
        clrscr();
        drawBorderr(startX, startY);

        printCentered(startX, startY, 2, "??? RESULTS ???", 14);

        char buffer[100];
        sprintf(buffer, "Player: %s", name);
        printCentered(startX, startY, 5, buffer, 11);
        sprintf(buffer, "Score: %d / 5 correct", score);
        printCentered(startX, startY, 6, buffer, 11);

        for (int i = 0; i < 5; i++) {
            if (correct[i])
                sprintf(buffer, "Sentence %d: Correct ? (%.2f sec)", i+1, times[i]);
            else
                sprintf(buffer, "Sentence %d: Wrong ? (%.2f sec)", i+1, times[i]);
            printCentered(startX, startY, 8+i, buffer, correct[i] ? 10 : 12);
        }

        sprintf(buffer, "Total Time: %.2f sec", totalTime);
        printCentered(startX, startY, 15, buffer, 14);

        printCentered(startX, startY, HEIGHT-3, "Press any key to continue...", 11);
        getch();

    } while (choice == 'Y');
}
