#include <windows.h>
#include <time.h>
#include <conio.h>
#include <string.h>
#include <stdio.h>

// Include your game files here 
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\guess game.c"
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\racing gameee.c"
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\manipulation number.c"
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\acknowledgementttt.c"
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\TypingGame.c"
#include "C:\Users\TUF\OneDrive\Documents\C project\rockPaperScissorsGame.c"
#include "C:\Users\TUF\OneDrive\Documents\C project\yesNoGame.c"
#include "C:\Users\TUF\OneDrive\Documents\C project\Head_And_Tail.c"
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\CC1202Header.h"

// ========= SUB MENU FOR OTHER GAMES =========
void displayOtherGames() {
    int width = 100;
    int height = 25;
    int x = 15, y = 5;
    int option = 1;

    while (1) {
        system("cls");

        // Draw border
        for (int i = 0; i < width; i++) {
            gsetTextColor(1);
            gotoxy(x + i, y); printf("\333");             
            gotoxy(x + i, y + height - 1); printf("\333"); 
        }
        for (int j = 0; j < height; j++) {
            gsetTextColor(1);
            gotoxy(x, y + j); printf("\333");              
            gotoxy(x + width, y + j); printf("\333");      
        }

        // Title
        gsetTextColor(11);
        gotoxy(x + (width / 2) - 8, y + 2);
        printf("[ OTHER GAMES ]");

        // Menu options (just print text)
        for (int i = 1; i <= 4; i++) {
            gotoxy(x + (width / 2) - 12, y + 6 + i * 3);
            if (option == i) {
                gsetTextColor(14); // highlight yellow
                printf(">> ");
            } else {
                gsetTextColor(7);
                printf("   ");
            }

            switch (i) {
                case 1: printf("1. Rock-Paper-Scissors"); break; // only text
                case 2: printf("2. Yes Or No"); break;
                case 3: printf("3. Head and Tail"); break;
                case 4: printf("Other Game 4"); break;
            }
        }

        // Back option
        gotoxy(x + (width / 2) - 12, y + height - 5);
        if (option == 5) {
            gsetTextColor(14);
            printf(">> Back to Main Menu");
        } else {
            gsetTextColor(7);
            printf("   Back to Main Menu");
        }

        // Footer
        gsetTextColor(8);
        gotoxy(x + (width / 2) - 20, y + height - 2);
        printf("Use UP/DOWN arrows to navigate | ENTER to select");

        // Key handling
        int key = _getch();
        if (key == 224) { key = _getch();
            if (key == 72) option = (option == 1) ? 5 : option - 1; // up
            else if (key == 80) option = (option == 5) ? 1 : option + 1; // down
        } else if (key == 13) { // ENTER
            system("cls");
            switch (option) {
                case 1: rockPaperScissorsGame(); break; // call after enter
                case 2:  yesNoGame(); break;
                case 3: coinTossGame(); break;
                case 4: /* call other game 4 */ break;
                case 5: return; // back to main menu
            }
        }
    }
}



// ========== MAIN MENU ==========
void displayMenu() {
    int width = 130;   // same as splash
    int height = 30;   // same as splash
    int x = 10, y = 5; 
    int option = 1; 

    while (1) {
        system("cls");

        // Draw border (blue, same as splash)
        for (int i = 0; i < width; i++) {
            gsetTextColor(1);
            gotoxy(x + i, y); printf("\333");             // top
            gotoxy(x + i, y + height - 1); printf("\333"); // bottom
        }
        for (int j = 0; j < height; j++) {
            gsetTextColor(1);
            gotoxy(x, y + j); printf("\333");              // left
            gotoxy(x + width, y + j); printf("\333");      // right
        }

        // Title
        gsetTextColor(11);
        gotoxy(x + (width / 2) - 10, y + 2);
        printf("[ GAME CONSOLE MENU ]");

        // Menu options (6 choices now)
        for (int i = 1; i <= 6; i++) {
            gotoxy(x + (width / 2) - 15, y + 8 + i * 3);
            if (option == i) {
                gsetTextColor(14); // highlight yellow
                printf(">> ");
            } else {
                gsetTextColor(7); // normal white
                printf("   ");
            }

            switch (i) {
                case 1: printf("Play Guessing Game!"); break;
                case 2: printf("Play Racing Game!"); break;
                case 3: printf("Play Trick Game!"); break;
                case 4: printf("Play Typing Game!"); break;
                case 5: printf("Other Games"); break;
                case 6: printf("Exit."); break;
            }
        }

        // Footer instructions
        gsetTextColor(8);
        gotoxy(x + (width / 2) - 25, y + height - 3);
        printf("Use UP/DOWN arrows to navigate | ENTER to select");

        // Key handling
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72) { // up
                option = (option == 1) ? 6 : option - 1;
            } else if (key == 80) { // down
                option = (option == 6) ? 1 : option + 1;
            }
        } else if (key == 13) { // enter
            system("cls");
            switch (option) {
                case 1: guessing_game(); break;
                case 2: race(); break;
                case 3: trickNum(); break;
                case 4: typingGame(); break;
                case 5: displayOtherGames(); break; // ✅ New submenu
                case 6: 
                    displayack();
                    printf("\nExiting program...\n");
                    return;
            }
            printf("\n\nPress Enter to return to the menu...");
            while (_getch() != 13);
        }
    }
}
