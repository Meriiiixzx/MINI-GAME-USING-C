#include "C:\Users\TUF\OneDrive\Documents\C project\CC1202Header.h"
#include "C:\\Users\\TUF\\OneDrive\\Documents\\C project\\CC1202Header.h"
#include <stdlib.h>
#include <time.h>

void type_text_centered(const char* text, int width, int y, int color, int delay_ms) {
    setColorTo(color);
    int len = strlen(text);
    int x = (width - len) / 2;
    for (int i = 0; i < len; i++) {
        gotoxy(x + i, y);
        printf("%c", text[i]);
        Sleep(delay_ms);
    }
    setColorTo(7);
}

void draw_border(int width, int height, int borderDelay) {
    int marginX = 5;
    int marginY = 2;
    setColorTo(9); // Blue

    for (int i = marginX; i < width - marginX; i++) {
        gotoxy(i, marginY); printf("\333"); Sleep(borderDelay);
        gotoxy(i, height - marginY); printf("\333"); Sleep(borderDelay);
    }
    for (int i = marginY + 1; i < height - marginY; i++) {
        gotoxy(marginX, i); printf("\333"); Sleep(borderDelay);
        gotoxy(width - marginX, i); printf("\333"); Sleep(borderDelay);
    }
    setColorTo(7);
}

void print_instructions_inside(int width, int startY) {
    int y = startY;
    type_text_centered("--- Welcome to the Number Guessing Game! ---", width, y++, 7, 10);
    type_text_centered("I have chosen a number between 1 and 100. Can you guess it?", width, y++, 7, 10);
    type_text_centered("Here are the hints based on your guesses:", width, y++, 7, 10);
    setColorTo(4); type_text_centered("1: Your guess is too high. (Red)", width, y++, 4, 5);
    setColorTo(2); type_text_centered("2: Your guess is high but close. (Green)", width, y++, 2, 5);
    setColorTo(3); type_text_centered("3: Your guess is too low. (Blue)", width, y++, 3, 5);
    setColorTo(6); type_text_centered("4: Your guess is low but close. (Yellow)", width, y++, 6, 5);
    setColorTo(7);
    type_text_centered("You have 8 attempts. Good luck!", width, y++, 7, 10);
    printf("\n");
}

void clear_line(int x_start, int y) {
    gotoxy(x_start, y);
    printf("                                                                                          ");
}

void guessing_game() {
    int target_number, guess, attempts = 0, max_attempts = 8;
    char play_again;
    int width = 140, height = 40, borderDelay = 1;
    int leftMargin = 10; // start of text block inside border
    int feedbackOffset = 1;

    do {
        srand(time(0));
        target_number = rand() % 100 + 1;
        attempts = 0;

        clrscr();
        draw_border(width, height, borderDelay);
        print_instructions_inside(width, 5);

        while (attempts < max_attempts) {
            int attemptY = 15 + attempts * 2;
            clear_line(leftMargin, attemptY);
            gotoxy(leftMargin, attemptY);
            printf("Attempt %d: Enter your guess: ", attempts + 1);

            if (scanf("%d", &guess) != 1) {
                setColorTo(12);
                clear_line(leftMargin, attemptY + feedbackOffset);
                gotoxy(leftMargin, attemptY + feedbackOffset);
                printf("Oops! Invalid input! Enter a number between 1 and 100.");
                setColorTo(7);
                while (getchar() != '\n'); 
                continue;
            }

            if (guess < 1 || guess > 100) {
                setColorTo(12);
                clear_line(leftMargin, attemptY + feedbackOffset);
                gotoxy(leftMargin, attemptY + feedbackOffset);
                printf("Invalid input! Please enter a number between 1 and 100.");
                setColorTo(7);
                continue;
            }

            attempts++;
            clear_line(leftMargin, attemptY + feedbackOffset);
            gotoxy(leftMargin, attemptY + feedbackOffset);

            if (guess > target_number + 10) {
                setColorTo(4); printf("%d is too high. Try a much lower number.", guess);
            } else if (guess > target_number) {
                setColorTo(2); printf("%d is high but close. Try slightly lower.", guess);
            } else if (guess < target_number - 10) {
                setColorTo(3); printf("%d is too low. Try a much higher number.", guess);
            } else if (guess < target_number) {
                setColorTo(6); printf("%d is low but close. Try slightly higher.", guess);
            } else {
                setColorTo(10);
                printf("Congratulations! You guessed %d in %d attempts!", target_number, attempts);
                printf(" Your score: %d", max_attempts - attempts + 1);
                setColorTo(7);
                break;
            }
            setColorTo(7);
        }

        int bottomY = height - 6; // inside border
        if (guess != target_number) {
            clear_line(leftMargin, bottomY - 1);
            gotoxy(leftMargin, bottomY - 1);
            setColorTo(12);
            printf("Game over! The correct number was %d.", target_number);
            setColorTo(7);
        }

        clear_line(leftMargin, bottomY);
        gotoxy(leftMargin, bottomY);
        printf("Thanks for playing! Goodbye.");
        clear_line(leftMargin + 5, bottomY + 1);
        gotoxy(leftMargin + 5, bottomY + 1);
        printf("Press Enter to return to the menu...");
        getchar();

        gotoxy(leftMargin, bottomY + 2);
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &play_again);
        while (getchar() != '\n');

    } while (play_again == 'y' || play_again == 'Y');
}
