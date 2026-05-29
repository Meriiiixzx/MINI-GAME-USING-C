#include "C:\Users\TUF\OneDrive\Documents\C project\CC1202Header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 80
#define HEIGHT 25

// ======================== UTILITY FUNCTIONS =========================
void gggotoxy(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void drawBorder(int x1, int y1, int x2, int y2) {
    for (int x = x1; x <= x2; x++) {
        gotoxy(x, y1); printf("\333");
        gotoxy(x, y2); printf("\333");
    }
    for (int y = y1; y <= y2; y++) {
        gotoxy(x1, y); printf("\333");
        gotoxy(x2, y); printf("\333");
    }
}

void printCentered(int left, int right, int row, const char* text, int color) {
    int len = strlen(text);
    int x = (left + right) / 2 - len / 2;
    setColorTo(color);
    gotoxy(x, row);
    printf("%s", text);
    setColorTo(15);
}

// Get console size (width x height)
void getConsoleSize(int *w, int *h) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    *w = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    *h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

// ======================== DIALOGUES =========================
const char *playerLines[15] = {
    "You can’t beat me, Computer!",
    "This round is mine!",
    "Better luck next time, machine!",
    "I’m unstoppable today!",
    "See? Humans are superior!",
    "I outsmarted you again!",
    "My instincts are sharper!",
    "The streak continues!",
    "You should give up now!",
    "Haha! Easy win!",
    "Didn’t expect that, huh?",
    "Skill beats code any day!",
    "Another point for me!",
    "You can’t keep up with me!",
    "This is getting fun!"
};

const char *computerLines[15] = {
    "You are no match for me!",
    "I won this round!",
    "My logic never fails!",
    "Another easy point!",
    "You cannot escape probability!",
    "See, I predicted your move!",
    "Cold logic beats luck!",
    "I am programmed to win!",
    "You should fear the machine!",
    "Victory again for me!",
    "Behold my computing power!",
    "Humans always fall short!",
    "I dominate this round!",
    "Skill? No, perfection!",
    "Resistance is useless!"
};

// ======================== GAME SCREENS ==============================
void welcomeScreen(int left, int top, int right, int bottom) {
    system("cls");
    drawBorder(left, top, right, bottom);

    printCentered(left, right, top + 2, "WELCOME TO THE COIN TOSS GAME", 14);
    printCentered(left, right, top + 4, "A fun guessing battle between YOU and the COMPUTER!", 11);
    printCentered(left, right, top + 5, "Guess correctly, earn points, and watch the banter!", 10);
    printCentered(left, right, top + 6, "First to outscore after 10 rounds wins!", 14);

    printCentered(left, right, top + 9, "Press any key to start...", 10);
    getch();
}

void getPlayerName(int left, int top, int right, int bottom, char *playerName) {
    system("cls");
    drawBorder(left, top, right, bottom);

    printCentered(left, right, top + 3, "ENTER YOUR NAME", 14);

    gotoxy((left + right) / 2 - 10, top + 6);
    setColorTo(11);
    printf("Name: ");
    setColorTo(15);
    scanf(" %[^\n]", playerName);
}

// ======================== GAME LOGIC ================================
int playRound(int round, const char *playerName, int left, int top, int right, int bottom, int *consecWrong) {
    system("cls");
    drawBorder(left, top, right, bottom);

    char buffer[50];
    sprintf(buffer, "Round %d of 10", round);
    printCentered(left, right, top + 2, buffer, 14);

    printCentered(left, right, top + 5, "Guess (H for Heads / T for Tails):", 10);
    char guess = toupper(getch());

    char guessWord[10];
    if (guess == 'H') strcpy(guessWord, "HEADS");
    else if (guess == 'T') strcpy(guessWord, "TAILS");
    else strcpy(guessWord, "INVALID");

    // Random toss
    const char *tossResult = (rand() % 2 == 0) ? "HEADS" : "TAILS";
    int playerCorrect = (strcmp(guessWord, tossResult) == 0);

    // Show toss result
    char tossMsg[50];
    sprintf(tossMsg, "Coin landed: %s", tossResult);
    printCentered(left, right, top + 8, tossMsg, 11);

    // Dialogue effect
    int randLine = rand() % 15;

    if (playerCorrect) {
        printCentered(left, right, top + 10, "Correct! +1 Point", 10);

        char dialogue[200];
        sprintf(dialogue, "%s: %s", playerName, playerLines[randLine]);
        printCentered(left, right, top + 12, dialogue, 11);

        *consecWrong = 0;
        return 1; // player scores
    } else {
        printCentered(left, right, top + 10, "Wrong! Computer +1", 12);

        char dialogue[200];
        sprintf(dialogue, "Computer: %s", computerLines[randLine]);
        printCentered(left, right, top + 12, dialogue, 12);

        (*consecWrong)++;
        return -1; // computer scores
    }
}

void showFinalResult(const char *playerName, int scoreUser, int scoreComp, int left, int top, int right, int bottom, int *playAgain) {
    system("cls");
    drawBorder(left, top, right, bottom);

    printCentered(left, right, top + 2, "FINAL GAME RESULT", 14);

    char buffer[100];
    sprintf(buffer, "Player: %s", playerName);
    printCentered(left, right, top + 5, buffer, 11);

    sprintf(buffer, "Your Score: %d", scoreUser);
    printCentered(left, right, top + 7, buffer, 10);

    sprintf(buffer, "Computer Score: %d", scoreComp);
    printCentered(left, right, top + 9, buffer, 12);

    if (scoreUser > scoreComp)
        printCentered(left, right, top + 12, "Winner: Player!", 10);
    else if (scoreUser < scoreComp)
        printCentered(left, right, top + 12, "Winner: Computer!", 12);
    else
        printCentered(left, right, top + 12, "It's a Tie!", 14);

    printCentered(left, right, top + 15, "Do you want to play again? (Y/N)", 14);
    char choice = toupper(getch());
    *playAgain = (choice == 'Y');
}

// ======================== MAIN GAME ================================
void coinTossGame() {
    srand(time(NULL));

    int playAgain = 1;

    while (playAgain) {
        int scoreUser = 0, scoreComp = 0;
        int consecutiveWrong = 0;
        char playerName[30];

        // Centering
        int consoleW, consoleH;
        getConsoleSize(&consoleW, &consoleH);

        int startX = (consoleW - WIDTH) / 2;
        int startY = (consoleH - HEIGHT) / 2;
        int left = startX, top = startY, right = startX + WIDTH, bottom = startY + HEIGHT;

        // Screens
        welcomeScreen(left, top, right, bottom);
        getPlayerName(left, top, right, bottom, playerName);

        // Play 10 rounds
        for (int round = 1; round <= 10; round++) {
            int result = playRound(round, playerName, left, top, right, bottom, &consecutiveWrong);

            if (result == 1) scoreUser++;
            else if (result == -1) scoreComp++;

            // Twist: 3 consecutive wrong
            if (consecutiveWrong == 3) {
                printCentered(left, right, top + 14, "Three wrong in a row! Computer gains +2 bonus!", 12);
                scoreComp += 2;
                consecutiveWrong = 0;
            }

            printCentered(left, right, bottom - 2, "Press any key for next round...", 14);
            getch();
        }

        // Final result + play again option
        showFinalResult(playerName, scoreUser, scoreComp, left, top, right, bottom, &playAgain);
    }
}

// ======================== MAIN =====================================
int main() {
    coinTossGame();
    return 0;
}
