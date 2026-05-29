
#include "C:\Users\TUF\OneDrive\Documents\C project\CC1202Header.h"
#include <stdbool.h>
#include <time.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>

const int CAR_COLORS[] = {12, 10, 11, 14, 13, 9, 3, 6, 5, 7};
const int FINISH_LINE = 100;
const int START_POS = 5;
const int NUM_CARS = 10;

int wins = 0, losses = 0;
char playerName[50]; // store player name

const char *CAR_SHAPES[10] = {
    "=(O)]»", "<=O=>", "[O]==>", "->O|-", "(o)==>",
    "=8==>", "/O\\--", "=[O]>", "0=0=>>", "<~O~>"
};

int getUserCarChoice();
void showWelcome();
void drawTrack();
void drawCar(int carId, int position);
void countdown();
void showResults(int rankings[], int userCar);
char getYesNoInput();
void playSoundBeep(int freq, int dur);
void announceLeader(int car);
void showLiveLeaderboard(int carPositions[]);
void race();

void playSoundBeep(int freq, int dur) {
    Beep(freq, dur);
}

void announceLeader(int car) {
    gotoxy(40, 2);
    setColorTo(CAR_COLORS[car]);
    printf("Car %c takes the lead!", 'A' + car);
    Sleep(300);
    gotoxy(40, 2);
    printf("                          ");
}

void showLiveLeaderboard(int carPositions[]) {
    int sorted[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) sorted[i] = i;

    for (int i = 0; i < NUM_CARS - 1; i++) {
        for (int j = 0; j < NUM_CARS - i - 1; j++) {
            if (carPositions[sorted[j]] < carPositions[sorted[j + 1]]) {
                int tmp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = tmp;
            }
        }
    }

    gotoxy(5, 30);
    setColorTo(11);
    printf("LIVE LEADERBOARD:  ");
    for (int i = 0; i < 3; i++) {
        setColorTo(CAR_COLORS[sorted[i]]);
        printf("Car %c ", 'A' + sorted[i]);
    }
}

void race() {
    char playAgain;
    
    do {
        showWelcome();
        int userCar = getUserCarChoice();
        srand(time(0));
        
        int carPositions[NUM_CARS];
        bool finished[NUM_CARS];
        int ranking[NUM_CARS];
        int rankCounter = 0;

        for (int i = 0; i < NUM_CARS; i++) {
            carPositions[i] = START_POS + 2;
            finished[i] = false;
        }

        drawTrack();
        
        for(int i = 0; i < NUM_CARS; i++) {
            drawCar(i, carPositions[i]);
        }
        countdown();

        int lastLeader = -1;

        while(rankCounter < NUM_CARS) {
            for(int i = 0; i < NUM_CARS; i++) {
                if(!finished[i]) {
                    gotoxy(carPositions[i], 5 + 2 * i);
                    printf("      ");
                    
                    int step = (rand() % 3) + 1;
                    if(rand() % 10 == 0) step += 2;
                    if(rand() % 20 == 0) step = 1;
                    
                    carPositions[i] += step;

                    if(carPositions[i] >= FINISH_LINE) {
                        carPositions[i] = FINISH_LINE;
                        finished[i] = true;
                        ranking[rankCounter++] = i;
                        if(rankCounter == 1) {
                            announceLeader(i);
                        }
                    }
                    
                    drawCar(i, carPositions[i]);
                }
            }
            showLiveLeaderboard(carPositions);

            int currentLeader = 0;
            for (int j = 1; j < NUM_CARS; j++) {
                if (carPositions[j] > carPositions[currentLeader]) currentLeader = j;
            }
            if (currentLeader != lastLeader && !finished[currentLeader]) {
                announceLeader(currentLeader);
                lastLeader = currentLeader;
            }

            Sleep(120);
        }

        showResults(ranking, userCar);
        
        setColorTo(CAR_COLORS[userCar]);
        gotoxy(20, 40);
        printf("Play again? (Y/N): ");
        playAgain = getYesNoInput();
    } while(playAgain == 'Y');

    system("cls");
    setColorTo(11);
    printf("\n  =================================================");
    printf("\n  ==           THANKS FOR PLAYING!               ==");
    printf("\n  =================================================\n");
    Sleep(2000);
    
    printf("Program Terminated!");
}

int getUserCarChoice() {
    int selectedCar = 0;
    int key;

    while(1) {
        system("cls");
        setColorTo(11);
        printf("\n  =================================================");
        printf("\n  ==          CHOOSE YOUR RACING CAR             ==");
        printf("\n  =================================================\n");

        for(int i = 0; i < NUM_CARS; i++) {
            if(i == selectedCar) {
                setColorTo(CAR_COLORS[i]);
                printf("       >> ");
            } else {
                printf("          ");
            }

            setColorTo(CAR_COLORS[i]);
            printf("Car %c", 'A' + i);

            if(i == selectedCar) {
                setColorTo(CAR_COLORS[i]);
                printf(" <<"); 
            }
            printf("\n");
        }

        setColorTo(7);
        printf("\n   Use UP/DOWN ARROWS to choose | ENTER to confirm");

        key = _getch();
        if (key == 0 || key == 0xE0) { 
            key = _getch();
            switch(key) {
                case 72: 
                    if(selectedCar > 0) selectedCar--;
                    break;
                case 80: 
                    if(selectedCar < NUM_CARS - 1) selectedCar++;
                    break;
            }
        } else if (key == 13) { 
            break;
        }
    }
    
    while(_kbhit()) _getch();
    
    return selectedCar;
}

void showWelcome() {
    system("cls");
    setColorTo(7);
    printf("\n  =================================================");
    printf("\n  ==             WELCOME TO THE GAME             ==");
    printf("\n  =================================================\n\n");

    printf("  Description:\n");
    printf("  This is a simple racing game where cars compete to reach\n");
    printf("  the finish line. You will choose a car, and it will race\n");
    printf("  against 9 other cars. First to cross the finish line wins!\n\n");

    printf("  Please enter your player name: ");
    fgets(playerName, sizeof(playerName), stdin);
    size_t len = strlen(playerName);
    if(len > 0 && playerName[len-1] == '\n') {
        playerName[len-1] = '\0';
    }

    printf("\n  Welcome, %s! Get ready to race!\n", playerName);
    printf("  Press any key to continue...");
    _getch();
}

void drawTrack() {
    system("cls");
    setColorTo(7);
    
    for(int i = 0; i < NUM_CARS; i++) {
        for (int j = 20; j < FINISH_LINE; j++) {
            setColorTo(CAR_COLORS[i]);
            gotoxy(j, 6 + 2 * i);
            printf("-");
            setColorTo(9);
            gotoxy(15, 5 + 2 * i);
            printf("| START");
            gotoxy(FINISH_LINE + 5, 5 + 2 * i);
            printf("| FINISH |");
        }
    }
}

void drawCar(int carId, int position) {
    gotoxy(position, 5 + 2 * carId);
    setColorTo(CAR_COLORS[carId]);
    printf("%s", CAR_SHAPES[carId]); 
}

void countdown() {
    setColorTo(10);
    gotoxy(40, 3);
    printf("READY");
    playSoundBeep(700, 300);
    Sleep(600);
    gotoxy(40, 3);
    printf("     ");
    for(int i = 3; i > 0 ; i--) {
        gotoxy(41, 3);
        printf("[%d]", i);
        playSoundBeep(600 + i * 100, 200);
        Sleep(600);
    }
    gotoxy(41, 3);
    printf("GO!!!");
    playSoundBeep(1000, 400);
    Sleep(500);
    gotoxy(40, 3);
    printf("         ");
}

void showResults(int rankings[], int userCar) {
    const char* titles[] = {
        "CHAMPION        ",
        "First Runner-Up ",
        "Second Runner-Up",
        "Third Runner-Up ",
        "Fourth Runner-Up",
        "Fifth Place     ",
        "Sixth Place     ",
        "Seventh Place   ",
        "Eighth Place    ",
        "Ninth Place     ",
        "Tenth Place     "
    };

    system("cls");
    setColorTo(11);
    printf("\n  =================================================");
    printf("\n  ==                RACE RESULTS                 ==");
    printf("\n  =================================================\n");
    
    gotoxy(10, 4);
    printf("Player: %s\n", playerName);

    for(int i = 0; i < NUM_CARS; i++) {
        int carIndex = rankings[i];
        setColorTo(CAR_COLORS[carIndex]);
        
        gotoxy(10, 6 + i * 2);
        printf("%s:", titles[i]);
        
        gotoxy(30, 6 + i * 2);
        printf("Car %c", 'A' + carIndex);
        
        if(carIndex == userCar) {
            setColorTo(CAR_COLORS[carIndex]);
            printf("  << YOUR CAR");
        }
    }

    setColorTo(CAR_COLORS[rankings[0]]);
    gotoxy(12, 28);
    printf("CONGRATULATIONS TO THE CHAMPION: Car %c!", 'A' + rankings[0]);
    
    if(rankings[0] == userCar) {
        wins++;
        setColorTo(14);
        gotoxy(20, 30);
        printf("YOU'RE THE RACING CHAMPION!");
    } else {
        losses++;
        setColorTo(14);
        gotoxy(22, 30);
        printf("Better luck next time!");
    }

    setColorTo(11);
    gotoxy(20, 34);
    printf("Your Total Stats - Wins: %d | Losses: %d", wins, losses);
}

char getYesNoInput() {
    char c;
    do {
        c = toupper(_getch());
    } while (c != 'Y' && c != 'N');
    return c;
}

//int main() {
  //race();
//}
