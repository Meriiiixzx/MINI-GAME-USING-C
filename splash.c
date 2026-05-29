#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <string.h>

#include "C:\Users\TUF\OneDrive\Documents\C project\Main menu.c"
// ========== HELPER FUNCTIONS ==========
void ddgotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void ddgsetTextColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void ddcolorDefault() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}

void vline(int x, int y, int len) {
    for (int i = 0; i < len; i++) {
        ddgotoxy(x, y + i); printf("\333"); Sleep(10);
    }
}

void hline(int x, int y, int len) {
    for (int i = 0; i < len; i++) {
        ddgotoxy(x + i, y); printf("\333"); Sleep(10);
    }
}

// ========== LETTER DRAW FUNCTIONS ==========
void drawM(int x, int y) {
    vline(x, y, 6);
    vline(x + 6, y, 6);
    ddgotoxy(x + 3, y + 2); printf("\333");
    ddgotoxy(x + 2, y + 1); printf("\333");
    ddgotoxy(x + 4, y + 1); printf("\333");
}

void drawI(int x, int y) {
    hline(x, y, 6);
    vline(x + 3, y, 6);
    hline(x, y + 5, 6);
}

void drawN(int x, int y) {
    vline(x, y, 6);
    vline(x + 6, y, 6);
    for (int i = 0; i < 6; i++) {
        ddgotoxy(x + i, y + i); printf("\333"); Sleep(10);
    }
}

void drawG(int x, int y) {
    hline(x, y, 6);
    hline(x, y + 5, 6);
    vline(x, y, 6);
    vline(x + 5, y + 2, 3);
    hline(x + 2, y + 3, 4);
}

void drawA(int x, int y) {
    hline(x + 1, y, 4);
    hline(x + 1, y + 3, 4);
    vline(x, y, 6);
    vline(x + 5, y, 6);
}

void drawE(int x, int y) {
    hline(x, y, 6);
    hline(x, y + 3, 5);
    hline(x, y + 5, 6);
    vline(x, y, 6);
}

void drawC(int x, int y) {
    hline(x, y, 6);
    vline(x, y, 6);
    vline(x + 5, y, 1);
    vline(x + 5, y + 5, 1);
    hline(x, y + 5, 6);
}

void drawDash(int x, int y) {
    ddgotoxy(x, y + 2); printf("-");
}

// ========== TITLE DRAWING ==========
void drawTitle(int startX, int startY) {
    int spacing = 9; // gap between letters
    int colors[11] = {4, 6, 2, 1, 5, 3, 14, 12, 9, 11, 10};

    ddgsetTextColor(colors[0]); drawM(startX, startY);
    ddgsetTextColor(colors[1]); drawI(startX + spacing, startY);
    ddgsetTextColor(colors[2]); drawN(startX + spacing * 2, startY);
    ddgsetTextColor(colors[3]); drawI(startX + spacing * 3, startY);
    ddgsetTextColor(colors[4]); drawDash(startX + spacing * 4, startY);
    ddgsetTextColor(colors[5]); drawG(startX + spacing * 5, startY);
    ddgsetTextColor(colors[6]); drawA(startX + spacing * 6, startY);
    ddgsetTextColor(colors[7]); drawM(startX + spacing * 7, startY);
    ddgsetTextColor(colors[8]); drawE(startX + spacing * 8, startY);
    ddgsetTextColor(colors[9]); drawDash(startX + spacing * 9, startY);
    ddgsetTextColor(colors[10]); drawC(startX + spacing * 10, startY);

    // Decorative stars under title
    for (int i = 0; i < 5; i++) {
        ddgsetTextColor(14);
        ddgotoxy(startX + i, startY + 7); printf("*");
        ddgotoxy(startX + spacing * 10 - i, startY + 7); printf("*");
        Sleep(50);
    }

    ddgsetTextColor(10);
    ddgotoxy(startX + 10, startY + 9);
    printf("Welcome to Mini-Game Box!");

    ddgsetTextColor(15);
    ddgotoxy(startX + 55, startY + 9);
    printf("Press any key to continue...");
}

// ========== SUPER MARIO STYLE BACKGROUND ==========
void drawBackground() {
    // Sky top (fill entire width)
    ddgsetTextColor(9);
    for(int y=0; y<5; y++){
        for(int x=0; x<180; x++){
            ddgotoxy(x, y); printf("\333");
        }
    }

    // Clouds (existing)
    ddgsetTextColor(15);
    for(int x=20; x<25; x++) { ddgotoxy(x,2); printf("\333"); }
    for(int x=40; x<46; x++) { ddgotoxy(x,1); printf("\333"); }
    for(int x=70; x<77; x++) { ddgotoxy(x,3); printf("\333"); }

    // --- EXTRA CLOUDS (added) ---
    for(int x=90; x<95; x++) { ddgotoxy(x,2); printf("\333"); }
    for(int x=110; x<116; x++) { ddgotoxy(x,1); printf("\333"); }
    for(int x=55; x<60; x++) { ddgotoxy(x,2); printf("\333"); }

    // Stars at top sky
    ddgsetTextColor(14);
    ddgotoxy(10,1); printf("*");
    ddgotoxy(30,2); printf("*");
    ddgotoxy(60,1); printf("*");
    ddgotoxy(100,2); printf("*");
    ddgotoxy(120,1); printf("*");

    // Grass bottom (fill entire width)
    ddgsetTextColor(2);
    for(int y=35; y<40; y++){
        for(int x=0; x<312; x++){
            ddgotoxy(x, y); printf("\333");
        }
    }

    // --- EXTRA GRASS LAYER (added) ---
    ddgsetTextColor(10);
    for(int y=33; y<35; y++){
        for(int x=0; x<158; x+=2){
            ddgotoxy(x, y); printf("\"");
        }
    }

    // Trees along grass
    int treePositions[] = {15, 30, 50, 70, 90, 110, 130};
    for(int t=0; t<7; t++){
        int tx = treePositions[t];
        ddgsetTextColor(6); // trunk
        for(int y=30; y<35; y++){
            ddgotoxy(tx, y); printf("\333");
        }
        ddgsetTextColor(10); // leaves
        for(int x=tx-2; x<=tx+2; x++){
            ddgotoxy(x,29); printf("\333");
        }
    }

    
    // Sun top-right
    ddgsetTextColor(14);
    ddgotoxy(135, 2); printf("\333\333\333");
}

// ========== SPLASH SCREEN ==========
void displaysplash() {
    system("cls");

    // Press key before splash
    ddgsetTextColor(15);
    ddgotoxy(65, 20);
    printf("Press any key to start splash...");
    getchar();

    system("cls");

    int width = 140;
    int height = 25;
    int borderDelay = 1;

    drawBackground(); // draw background first

    // Draw borders (outer)
    for (int x = 10; x < width; x++) {
        ddgsetTextColor(14); ddgotoxy(x, 5); printf("\333");
        ddgsetTextColor(10); ddgotoxy(x, height - 1); printf("\333");
        Sleep(borderDelay);
    }
    for (int y = 5; y < height; y++) {
        ddgsetTextColor(10); ddgotoxy(10, y); printf("\333");
        ddgsetTextColor(14); ddgotoxy(width, y); printf("\333");
        Sleep(borderDelay);
    }

    // --- DOUBLE BORDER (added inner layer) ---
    for (int x = 12; x < width-2; x++) {
        ddgsetTextColor(8); ddgotoxy(x, 7); printf("\333");
        ddgotoxy(x, height - 3); printf("\333");
    }
    for (int y = 7; y < height-2; y++) {
        ddgsetTextColor(8); ddgotoxy(12, y); printf("\333");
        ddgotoxy(width-2, y); printf("\333");
    }

    ddcolorDefault();

    int startX = 16, startY = 10;
    drawTitle(startX, startY);

    getchar(); // wait before moving to menu
}


int main() {
    displaysplash();
    displayMenu();
    return 0;
}
