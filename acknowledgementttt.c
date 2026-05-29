#include <stdio.h>
#include <conio.h>
#include <windows.h>

// Function to move the cursor to a specific position
void ggotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Function to get the console width
int getConsoleWidth() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int width = 80;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    }
    return width;
}

// Function to set the text color
void gsetTextColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Reset color
void colorDefaultt() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}

// Function to display project credits
void displayack() {
    system("cls"); // Clear the console

    int borderDelay = 5;
    int consoleWidth = getConsoleWidth();
    int centerX = consoleWidth / 2;
    int offsetX = centerX - 55;

    // ======================== LETTER E ============================ //
    for (int y = 5; y < 17; y++) {
        gsetTextColor(12);
        ggotoxy(17 + offsetX, y);
        printf("\333");
        Sleep(borderDelay);
    }
    for (int x = 17; x <= 34; x++) {
        gsetTextColor(12);
        ggotoxy(x + offsetX, 5);  printf("\333");
        ggotoxy(x + offsetX, 11); printf("\333");
        ggotoxy(x + offsetX, 17); printf("\333");
        Sleep(borderDelay);
        colorDefault();
    }

    // ======================== LETTER X ============================ //
    for (int i = 0; i < 12; i++) {
        gsetTextColor(10);
        ggotoxy(40 + offsetX + i, 5 + i);  printf("\333");
        ggotoxy(51 + offsetX - i, 5 + i);  printf("\333");
        Sleep(borderDelay);
    }
    for (int i = 0; i < 12; i++) {
        gsetTextColor(10);
        ggotoxy(40 + offsetX + i, 17 - i); printf("\333");
        ggotoxy(51 + offsetX - i, 17 - i); printf("\333");
        Sleep(borderDelay);
        colorDefault();
    }

    // ======================== LETTER I ============================ //
    for (int y = 5; y <= 17; y++) {
        gsetTextColor(11);
        ggotoxy(60 + offsetX, y);
        printf("\333");
        Sleep(borderDelay);
    }
    for (int x = 57; x <= 63; x++) {
        gsetTextColor(11);
        ggotoxy(x + offsetX, 5);  printf("\333");
        ggotoxy(x + offsetX, 17); printf("\333");
        Sleep(borderDelay);
        colorDefault();
    }

    // ======================== LETTER T ============================ //
    for (int x = 70; x <= 86; x++) {
        gsetTextColor(14);
        ggotoxy(x + offsetX, 5);
        printf("\333");
        Sleep(borderDelay);
    }
    for (int y = 5; y <= 17; y++) {
        gsetTextColor(14);
        ggotoxy(78 + offsetX, y);
        printf("\333");
        Sleep(borderDelay);
        colorDefault();
    }

    // ======================== BORDER DESIGN ============================ //
    gsetTextColor(8);
    for (int i = 10; i < consoleWidth - 10; i++) {
        ggotoxy(i, 3);  printf("\333");
        ggotoxy(i, 19); printf("\333");
    }
    for (int j = 3; j <= 19; j++) {
        ggotoxy(10, j);  printf("\333");
        ggotoxy(consoleWidth - 10, j); printf("\333");
    }
    colorDefault();

   // Helper function para i-center text
void printCentered(const char* text, int y, int centerX) {
    int len = strlen(text);
    int x = centerX - (len / 2);   // para naka-center
    ggotoxy(x, y);
    printf("%s", text);
}

// ======================== CREDITS ============================ //
gsetTextColor(15);
printCentered("PROJECT CREDITS", 22, centerX);

printCentered("This project was created and developed by:", 24, centerX);

gsetTextColor(10);
printCentered("Mary Josan S. Gallardo", 26, centerX);

// ======================== ENDING MESSAGE ============================ //
gsetTextColor(8);
printCentered("------------------------------------------------------------", 29, centerX);

gsetTextColor(14);
printCentered("Thank you for using this program!", 30, centerX);

gsetTextColor(10);
printCentered("Developed with dedication.", 31, centerX);

gsetTextColor(8);
printCentered("------------------------------------------------------------", 32, centerX);

gsetTextColor(12);
printCentered("~ Program Ended Gracefully ~", 34, centerX);

colorDefault();


    // Wait for user input
    getch();
    system("cls");
}
