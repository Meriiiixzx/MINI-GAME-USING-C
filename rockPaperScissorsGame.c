#include "C:\Users\TUF\OneDrive\Documents\C project\CC1202Header.h"
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 22

// ? Local helper: kunin console size
void ddgetConsoleSize(int *width, int *height) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

    if (GetConsoleScreenBufferInfo(hStdOut, &csbi)) {
        *width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        *height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    } else {
        *width = 80;
        *height = 25;
    }
}

// ? Local helper: draw border
void ssdrawBorder(int startX, int startY) {
    for (int x = 0; x < WIDTH; x++) {
        gotoxy(startX + x, startY);
        printf("\333");
        gotoxy(startX + x, startY + HEIGHT - 1);
        printf("\333");
    }
    for (int y = 0; y < HEIGHT; y++) {
        gotoxy(startX, startY + y);
        printf("\333");
        gotoxy(startX + WIDTH - 1, startY + y);
        printf("\333");
    }
    gotoxy(startX, startY); printf("\333");
    gotoxy(startX + WIDTH - 1, startY); printf("\333");
    gotoxy(startX, startY + HEIGHT - 1); printf("\333");
    gotoxy(startX + WIDTH - 1, startY + HEIGHT - 1); printf("\333");
}

// ? Local helper: print centered text
void sprintCentered(int startX, int startY, int offsetY, const char *text, int color) {
    int len = strlen(text);
    int posX = startX + (WIDTH - len) / 2;
    int posY = startY + offsetY;
    setColorTo(color);
    gotoxy(posX, posY);
    printf("%s", text);
    setColorTo(15); // reset
}

void rockPaperScissorsGame() {
    int consoleW, consoleH;
    getConsoleSize(&consoleW, &consoleH);

    int startX = (consoleW - WIDTH) / 2;
    int startY = (consoleH - HEIGHT) / 2;

    char choice;
    do {
        clrscr();
        ssdrawBorder(startX, startY);
        printCentered(startX, startY, 2, "\333\333\333 | ROCK-PAPER-SCISSORS GAME | \333\333\333", 14);
        printCentered(startX, startY, 4, "Beat the computer!", 10);
        printCentered(startX, startY, 6, "Play game? (Y/N): ", 14);

        choice = toupper(getch());
        if (choice == 'N') {
            clrscr();
            return;
        }

        char playerName[50];
        clrscr();
        ssdrawBorder(startX, startY);
        printCentered(startX, startY, HEIGHT/2 - 2, "Enter your name: ", 14);
        gotoxy(startX + WIDTH/2 - 10, startY + HEIGHT/2);
        setColorTo(11);
        fgets(playerName, sizeof(playerName), stdin);
        playerName[strcspn(playerName, "\n")] = 0;
        setColorTo(15);

        srand(time(NULL));
        int playerScore = 0, compScore = 0;

        for (int round = 1; round <= 5; round++) {
            clrscr();
            ssdrawBorder(startX, startY);
            char label[50];
            sprintf(label, "Round %d / 5", round);
            printCentered(startX, startY, 2, label, 14);

            char *options[3] = {"ROCK", "PAPER", "SCISSORS"};
            char compChoice[20];
            strcpy(compChoice, options[rand() % 3]);

            char playerChoice[20];
            int validInput = 0;
            while (!validInput) {
                printCentered(startX, startY, 5, "Choose: (R)ock / (P)aper / (S)cissors", 10);
                gotoxy(startX + WIDTH/2 - 10, startY + 7);
                char c = toupper(getch());
                if (c == 'R') { strcpy(playerChoice, "ROCK"); validInput = 1; }
                else if (c == 'P') { strcpy(playerChoice, "PAPER"); validInput = 1; }
                else if (c == 'S') { strcpy(playerChoice, "SCISSORS"); validInput = 1; }
            }

            int roundResult = 0;
            if (strcmp(playerChoice, compChoice) == 0) roundResult = 0;
            else if (
                (strcmp(playerChoice,"ROCK")==0 && strcmp(compChoice,"SCISSORS")==0) ||
                (strcmp(playerChoice,"PAPER")==0 && strcmp(compChoice,"ROCK")==0) ||
                (strcmp(playerChoice,"SCISSORS")==0 && strcmp(compChoice,"PAPER")==0)
            ) roundResult = 1;
            else roundResult = 2;

            if (roundResult == 1) playerScore++;
            else if (roundResult == 2) compScore++;

            char result[100];
            if (roundResult == 0)
                sprintf(result, "Tie! You: %s | CPU: %s", playerChoice, compChoice);
            else if (roundResult == 1)
                sprintf(result, "You Win! You: %s | CPU: %s", playerChoice, compChoice);
            else
                sprintf(result, "You Lose! You: %s | CPU: %s", playerChoice, compChoice);

            printCentered(startX, startY, 10, result, roundResult==1?10:(roundResult==2?12:14));

            char scoreBoard[50];
            sprintf(scoreBoard, "Score => %s: %d | CPU: %d", playerName, playerScore, compScore);
            printCentered(startX, startY, HEIGHT-5, scoreBoard, 11);

            printCentered(startX, startY, HEIGHT-3, "Press any key for next round...", 11);
            getch();
        }

        clrscr();
        ssdrawBorder(startX, startY);
        char finalResult[100];
        if (playerScore > compScore)
            sprintf(finalResult, "\333\333\333 | Congratulations %s! You won the game!| \333\333\333", playerName);
        else if (playerScore < compScore)
            sprintf(finalResult, " Sorry %s! CPU won the game.", playerName);
        else
            sprintf(finalResult, "? It's a tie! Well played %s!", playerName);

        printCentered(startX, startY, HEIGHT/2, finalResult, 14);
        char finalScore[50];
        sprintf(finalScore, "Final Score => %s: %d | CPU: %d", playerName, playerScore, compScore);
        printCentered(startX, startY, HEIGHT/2 + 2, finalScore, 11);
        printCentered(startX, startY, HEIGHT-3, "Press any key to continue...", 11);
        getch();

    } while (choice == 'Y');
}

//int main() {
  //  rockPaperScissorsGame();
  //  return 0;
//}
