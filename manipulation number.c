#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\CC1202Header.h"

// Function to set console text color
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Function to draw a border with optional delay
void drawBorder(int width, int height, int borderDelay) {
    for (int x = 0; x <= width; x++) {
        gotoxy(x, 0);
        printf("\333");
        delay(borderDelay);
        gotoxy(x, height);
        printf("\333");
        delay(borderDelay);
    }
    for (int y = 0; y <= height; y++) {
        gotoxy(0, y);
        printf("\333");
        delay(borderDelay);
        gotoxy(width, y);
        printf("\333");
        delay(borderDelay);
    }
}

// Function to show random magic words
void magicWords(int width, int height) {
    const char* words[3] = {
        "? Believe in your number magic! ?",
        "?? Math tricks are fun! ??",
        "?? Watch carefully and enjoy! ??"
    };
    srand(time(NULL));
    int index = rand() % 3;
    gotoxy(width/2 - 20, height - 2);
    setColor(14); // yellow
    printf("%s", words[index]);
}

void trickNum() {
    int originalNum, num;
    char choice;
    srand(time(NULL));

    int width = 140;
    int height = 40;
    int borderDelay = 2;
    int padding = 4; // distance from border

    system("cls");
    setColor(15); // White text
    drawBorder(width, height, borderDelay);

    // Banner at the top
    gotoxy(width/2 - 20, 1);
    printf("+----------------------------------------+");
    gotoxy(width/2 - 20, 2);
    printf("¦     Welcome to Number Trick Game!      ¦");
    gotoxy(width/2 - 20, 3);
    printf("+----------------------------------------+");

    gotoxy(width/2 - 30, 5);
    setColor(11); // cyan
    printf("Description: Follow the steps carefully, enter numbers, and watch the magic happen!");
    delay(1000);
    gotoxy(width/2 - 10, 7);
    setColor(15);
    printf("Press any key to start...");
    getch();

    system("cls");
    drawBorder(width, height, borderDelay);

    // Steps with padding from the left
    setColor(15); // white
    gotoxy(padding, 2);
    printf("Step 1: Think of a number and enter it: ");
    scanf("%d", &originalNum);

    gotoxy(padding, 4);
    printf("Step 2: Double your number and enter the result: ");
    scanf("%d", &num);

    gotoxy(padding, 6);
    printf("Step 3: Add 10 to the result and enter it: ");
    scanf("%d", &num);

    gotoxy(padding, 8);
    printf("Step 4: Divide the result by 2 and enter it: ");
    scanf("%d", &num);

    gotoxy(padding, 10);
    printf("Step 5: Subtract your original number from the result and enter it: ");
    scanf("%d", &num);

    // Random operations
    for (int i = 0; i < 5; i++) {
        int operation = rand() % 4;
        int randomNum = rand() % 50 + 1;

        gotoxy(padding, 12 + i*2);
        printf("Step %d: ", i + 6);
        switch (operation) {
            case 0:
                printf("Adding %d...\n", randomNum);
                num += randomNum;
                break;
            case 1:
                printf("Subtracting %d...\n", randomNum);
                num -= randomNum;
                break;
            case 2:
                printf("Multiplying by %d...\n", randomNum);
                num *= randomNum;
                break;
            case 3:
                if (randomNum != 0) {
                    printf("Dividing by %d...\n", randomNum);
                    num /= randomNum;
                } else {
                    printf("Cannot divide by zero. Skipping this operation.");
                    i--;
                }
                break;
        }
        delay(1500);
    }

   // Flip animation with border (wider)
for (int x = 51; x < 90; x++) {   // top border
    gotoxy(x, 13);
    printf("\333");
    delay(25);
}
for (int x = 50; x < 91; x++) {   // bottom border
    gotoxy(x, 18);
    printf("\333");
    delay(25);
}
for (int y = 13; y < 19; y++) {   // left border
    gotoxy(50, y);
    printf("\333");
    delay(25);
}
for (int y = 13; y < 19; y++) {   // right border
    gotoxy(90, y);
    printf("\333");
    delay(25);
}


    // Display final result clearly
    gotoxy(52, 15);
    setColor(14); // yellow
    printf("Watch them flip!");
    delay(1000);
    gotoxy(52, 16);
    setColor(10); // green
    printf("Final result: %d", num);

    // Show magic words at bottom
    magicWords(width, height);

    // Play again option
    gotoxy(52, 22);
    setColor(15); // white
    printf("Play Again? (Y/N)");

    do {
        gotoxy(52, 23);
        printf("Choice: ");
        scanf(" %c", &choice);

        if (choice == 'Y' || choice == 'y') {
            system("cls");
            trickNum();
        }
        else if (choice == 'N' || choice == 'n') {
            system("cls");
            gotoxy(0, height + 1);
            break;
        }
    } while (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n');
}
