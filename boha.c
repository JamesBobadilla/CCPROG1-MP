#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <limits.h>

void saveGame(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int ap, int MAX_LEVEL, int MAX_BP, 
int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, 
int daysElapsed, int outingsAttended, 
int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland);

void loadGame(int *mathLvl, int *peLvl, int *mathExp, int *peExp, 
              int *bpDamian, int *bpBecky, int *bpHenderson, int *bpBond, 
              int *ap, int *MAX_LEVEL, int *MAX_BP,
              int *bestAnglePark, int *bestAngleMall, int *bestAngleBeach, int *bestAngleAquarium,
              int *bestAngleMuseum, int *bestAngleAmusement, int *bestAngleDogland,
              int *daysElapsed, int *outingsAttended,
              int *magicNumberPark, int *magicNumberMall, int *magicNumberBeach, int *magicNumberAquarium,
              int *magicNumberMuseum, int *magicNumberAmusement, int *magicNumberDogland);

int timedInput(int TIME_LIMIT) {
    int number = 0;
    int sign = 1;
    int inputStarted = 0;
    int finished = 0;   // NEW flag to control when to stop
    int result = INT_MIN;
    time_t startTime = time(NULL);

    printf("Answer (You have %d seconds): ", TIME_LIMIT);

    while ((int)(time(NULL) - startTime) < TIME_LIMIT && !finished) {
        if (_kbhit()) {
            char ch = _getch();

            if (ch >= '0' && ch <= '9') {
                number = number * 10 + (ch - '0');
                putchar(ch);
                inputStarted = 1;
            } 
            else if (ch == '-' && !inputStarted) {
                sign = -1;
                putchar(ch);
            } 
            else if (ch == '\r') {  
                result = number * sign;  // compute final answer
                finished = 1;           
            }
        }
    }

    if (!finished) {
        printf("\nTime's up! Question skipped.\nPress Enter to continue...");
        getchar();
        result = INT_MIN; // timeout result
    }

    return result;
}

void morningDialog(int day){
	system("cls");
    printf("Day #%d\n", day);
    printf("Venue: Eden Academy\n\n");

    printf("The sun peeks through the window. You stretch and yawn.\n");
    printf("Anya: Good morning!\n");
    printf("Press any key to respond...\n");

    getchar();
    
    printf("Damian: Hmm... morning, Anya. Did you sleep well?\n");
    printf("Anya: Yes, thank you! \n");
    printf("Press any key to respond...\n");
    
    getchar();
    
    printf("Becky: Morning! I hope you are ready for some fun today.\n");
    printf("Anya: Absolutely!\n");
    printf("Press any key to respond...\n");

    getchar();
    
    printf("Henderson: Do not forget your studies today. Let us make it productive!\n");
    printf("Anya: Got it!\n");
    printf("Press any key to respond...\n");

    getchar();
}

char *getOutingVenue(char nextOuting) {
    char *venue;

    switch(nextOuting) {
        case 1: venue = "Park"; break;
        case 2: venue = "City Mall"; break;
        case 3: venue = "Ostania Beach"; break;
        case 4: venue = "West Berlint Aquarium"; break;
        case 5: venue = "Ostania Art Museum"; break;
        case 6: venue = "Berlint Mouseney Land"; break;
        case 7: venue = "Park Avenue Dogland"; break;
        default: venue = "Unknown Venue"; break;
    }
    return venue; 
}

int ExpNeeded(int lvl) {
    int needed;

    if (lvl == 1)
        needed = 5;
    else if (lvl == 2)
        needed = 10;
    else if (lvl == 3)
        needed = 15;
    else
        needed = 0;

    return needed;
}

char *getPhotoRating(int closestDiff) {
    char *rating;

    if (closestDiff < 0) {
        rating = "NOT GOOD";
    } else if (closestDiff == 0) {
        rating = "PERFECT (Complete)";
    } else if (closestDiff <= 10) {
        rating = "VERY GOOD";
    } else if (closestDiff <= 100) {
        rating = "OKAY";
    } else {
        rating = "NOT GOOD";
    }

    return rating;
}

int attemptBond(int *bp, int maxBP, int *ap, int chancePercent) {
    int roll = rand() % 100;
    int result = -1;

    if (*bp < maxBP) {
        (*ap)--;

        if (roll < chancePercent) {
            (*bp)++;
            if (*bp == maxBP) {
                *ap += 3;
            }
            result = 1;
        } else {
            result = 0;
        }
    } else {
        int freeRoll = rand() % 100;
        if (freeRoll < 50) {
            *ap += 2;
            result = 2;
        } else {
            (*ap)--;
            result = 3;
        }
    }
    return result;
}

void showStats(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int ap, int MAX_LEVEL, int MAX_BP, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int daysElapsed, int outingsAttended, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland) {
    system("cls");
    printf("OVERALL STATUS\n");
    printf("Days Elapsed: %d\n", daysElapsed);
    printf("Outings Attended: %d\n", outingsAttended);
    printf("Math Level: %d\n", mathLvl);
    printf("PE Level: %d\n", peLvl);
    printf("\nBond Level with Damian Desmond: ");
    if (bpDamian < 0) printf("N/A\n");
    else if (bpDamian >= MAX_BP) printf("MAX\n");
    else printf("%d\n", bpDamian);

    printf("Bond Level with Becky Blackbell: ");
    
    if (bpBecky < 0) printf("N/A\n");
    else if (bpBecky >= MAX_BP) printf("MAX\n");
    else printf("%d\n", bpBecky);

    printf("Bond Level with Mr. Henderson: ");
    if (bpHenderson < 0) printf("N/A\n");
    else if (bpHenderson >= MAX_BP) printf("MAX\n");
    else printf("%d\n", bpHenderson);

    printf("Bond Level with Bond Forger: ");
    if (bpBond < 0) printf("N/A\n");
    else if (bpBond >= MAX_BP) printf("MAX\n");
    else printf("%d\n", bpBond);

    printf("\nAP: %d\n", ap);

int closestDiffPark;
if (bestAnglePark == -1) closestDiffPark = -1;
else closestDiffPark = abs(magicNumberPark - bestAnglePark);

int closestDiffMall;
if (bestAngleMall == -1) closestDiffMall = -1;
else closestDiffMall = abs(magicNumberMall - bestAngleMall);

int closestDiffBeach;
if (bestAngleBeach == -1) closestDiffBeach = -1;
else closestDiffBeach = abs(magicNumberBeach - bestAngleBeach);

int closestDiffAquarium;
if (bestAngleAquarium == -1) closestDiffAquarium = -1;
else closestDiffAquarium = abs(magicNumberAquarium - bestAngleAquarium);

int closestDiffMuseum;
if (bestAngleMuseum == -1) closestDiffMuseum = -1;
else closestDiffMuseum = abs(magicNumberMuseum - bestAngleMuseum);

int closestDiffAmusement;
if (bestAngleAmusement == -1) closestDiffAmusement = -1;
else closestDiffAmusement = abs(magicNumberAmusement - bestAngleAmusement);

int closestDiffDogland;
if (bestAngleDogland == -1) closestDiffDogland = -1;
else closestDiffDogland = abs(magicNumberDogland - bestAngleDogland);

    printf("\nMemorable Photo Levels:\n");
    printf("Park                    : %s\n", getPhotoRating(closestDiffPark));
    printf("City Mall               : %s\n", getPhotoRating(closestDiffMall));
    printf("Ostania Beach           : %s\n", getPhotoRating(closestDiffBeach));
    printf("West Berlint Aquarium   : %s\n", getPhotoRating(closestDiffAquarium)); 
    printf("Ostania Art Museum      : %s\n", getPhotoRating(closestDiffMuseum));
    printf("Berlint Mouseney Land   : %s\n", getPhotoRating(closestDiffAmusement));
    printf("Park Avenue Dogland     : %s\n", getPhotoRating(closestDiffDogland));

    printf("\nPress Enter to Return...");
    while (getchar() != '\n');
}

void studyMinigame(int *mathLvl, int *mathExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue) {

    int canStudy = 1;
    int lucky = 0;
    int perfect = 0;
    const int TIME_LIMIT = 20;

    if (*ap <= 0) {
        printf("\nNot enough AP to study Math!\nPress Enter...\n");
        getchar();
        canStudy = 0;  // Skip the minigame if no AP
    }

    if (canStudy) {
        (*ap)--;

        int correct = 0;
        int i, total, a, b, ans;
        char op;

        if (*mathLvl == 1) {
            total = 5;
        } else {
            total = 10;
        }

        for (i = 0; i < total; i++) {
            // Generate question
            if (*mathLvl == 1) {
                a = rand() % 999 + 1;
                b = rand() % 999 + 1;
                if (rand() % 2 == 0) {
                    op = '+';
                } else {
                    op = '-';
                }
            } else if (*mathLvl == 2) {
                int choice = rand() % 3;
                if (choice == 0) {
                    a = rand() % 9999 + 1;
                    b = rand() % 9999 + 1;
                    op = '+';
                } else if (choice == 1) {
                    a = rand() % 9999 + 1;
                    b = rand() % 9999 + 1;
                    op = '-';
                } else {
                    a = rand() % 20 + 1;
                    b = rand() % 20 + 1;
                    op = '*';
                }
            } else {
                int choice = rand() % 3;
                if (choice == 0) {
                    a = rand() % 9999 + 1;
                    b = rand() % 9999 + 1;
                    op = '+';
                } else if (choice == 1) {
                    a = rand() % 9999 + 1;
                    b = rand() % 9999 + 1;
                    op = '-';
                } else {
                    a = rand() % 50 + 1;
                    b = rand() % 50 + 1;
                    op = '*';
                }
            }

            int validInput = 0;
            ans = INT_MIN; // Default if timeout occurs

            while (!validInput) {
                system("cls");
                printf("Minigame: Studying with Loid!\n");
                printf("Question #%d of %d\n", i + 1, total);
                printf("Loid: What is %d %c %d?\n", a, op, b);

                ans = timedInput(TIME_LIMIT);
                validInput = 1;  // Exit input loop regardless of timeout or input
            }

            int correctAns;
            if (op == '+') {
                correctAns = a + b;
            } else if (op == '-') {
                correctAns = a - b;
            } else {
                correctAns = a * b;
            }

            if (ans == correctAns) correct++;
        }

        // Calculate score & EXP
        double scorePercent = (double)correct / total;
        int expGained = 0;

        if (*mathLvl < 4) {
            if (scorePercent == 1.0) {
                expGained = 3;
            } else if (scorePercent >= 0.8) {
                expGained = 2;
            } else if (scorePercent >= 0.6) {
                expGained = 1;
            }

            *mathExp += expGained;

            int expToLevel;
            if (*mathLvl == 1) {
                expToLevel = 5;
            } else if (*mathLvl == 2) {
                expToLevel = 10;
            } else {
                expToLevel = 15;
            }

            if (*mathExp >= expToLevel) {
                *mathLvl += 1;
                *mathExp = 0;
                printf("Math Level Up!\n");
            }

            if (scorePercent == 1.0 && rand() % 100 < 50) {
                (*ap)++;
                lucky = 1;
            }
        } else {
            if (scorePercent == 1.0) {
                (*ap) += 2;
                perfect = 1;
            }
        }

        // Show results
        system("cls");
        printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillNextOuting);
        printf("Afternoon                                                           Next Outing Venue: %s\n", nextOutingVenue);
        printf("Venue: Home                                                         AP Remaining: %d\n", *ap);
        printf("\nMinigame: Studying with Loid!\n");
        printf("Loid: Excellent work, Anya!\n");
        printf("Anya: Anya smart! Anya getting good! Waku waku!!!!!\n\n");

        if (lucky) printf("Lucky! AP did not decrease and you gained +1 AP!\n\n");
        if (perfect) printf("Perfect score at MAX Level! AP did not decrease and +2 AP gained!\n\n");

        printf("Game Complete!\n");
        printf("Total Score: %d / %d\n", correct, total);

        if (*mathLvl < 4) {
            int expToLevel;
            if (*mathLvl == 1) {
                expToLevel = 5;
            } else if (*mathLvl == 2) {
                expToLevel = 10;
            } else {
                expToLevel = 15;
            }
            printf("EXP Gained: %d EXP\n", expGained);
            printf("Current EXP: %d / %d EXP\n", *mathExp, expToLevel);
        }

        printf("Current Math Level: %d\n", *mathLvl);
        printf("Current AP: %d\n", *ap);
        printf("\nPress Enter to Continue...\n");
        getchar();
    }
}

void peMinigame(int *peLvl, int *peExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue){
    int total = 10;
    int correct = 0;
    int promptCode, i;
    char input;
    int expGained = 0;
    int bonusObtained = 0;
    int canTrain = 1;
    const int TIME_LIMIT = 5; // seconds for each move

    if (*ap <= 0) {
        printf("\nNot enough AP to train PE!\nPress Enter...\n");
        getchar(); getchar();
        canTrain = 0;
    }

    if (canTrain) {
        (*ap)--;

        for (i = 0; i < total; i++) {
            if (*peLvl == 1) promptCode = rand() % 4 + 1;
            else if (*peLvl == 2) promptCode = rand() % 8 + 1;
            else promptCode = rand() % 16 + 1;

            int validInput = 0;
            while (!validInput) {
                system("cls");
                printf("Minigame: Train Physical Activity with Yor!\n");
                printf("Current PE Level: Level %d\n", *peLvl);
                printf("Move #%d of %d\n", i + 1, total);

                switch (promptCode) {
                    case 1: printf("Yor: Anya-san, Up!\n"); break;
                    case 2: printf("Yor: Anya-san, Down!\n"); break;
                    case 3: printf("Yor: Anya-san, Left!\n"); break;
                    case 4: printf("Yor: Anya-san, Right!\n"); break;
                    case 5: if (*peLvl >= 2) printf("Yor: Anya-san, North!\n"); break;
                    case 6: if (*peLvl >= 2) printf("Yor: Anya-san, South!\n"); break;
                    case 7: if (*peLvl >= 2) printf("Yor: Anya-san, East!\n"); break;
                    case 8: if (*peLvl >= 2) printf("Yor: Anya-san, West!\n"); break;
                    case 9: if (*peLvl >= 3) printf("Yor: UP AHEAD!\n"); break;
                    case 10: if (*peLvl >= 3) printf("YOR: BEHIND YOU!\n"); break;
                    case 11: if (*peLvl >= 3) printf("Yor: TO THE LEFT!\n"); break;
                    case 12: if (*peLvl >= 3) printf("Yor: TO THE RIGHT!\n"); break;
                    case 13: if (*peLvl >= 3) printf("Yor: Northwest!\n"); break;
                    case 14: if (*peLvl >= 3) printf("Yor: Northeast!\n"); break;
                    case 15: if (*peLvl >= 3) printf("Yor: Southwest!\n"); break;
                    case 16: if (*peLvl >= 3) printf("Yor: Southeast!\n"); break;
                }

                printf("Anya: Anya goes...\n(Action) (You have %d seconds): ", TIME_LIMIT);

                time_t startTime = time(NULL);
                int timeElapsed = 0;
                input = 0;
                int timedOut = 0;

                while (!input && timeElapsed < TIME_LIMIT) {
                    if (kbhit()) {
                        input = getchar();
                        while (getchar() != '\n'); // flush extra input
                    }
                    timeElapsed = (int)(time(NULL) - startTime);
                    if (!input && timeElapsed >= TIME_LIMIT) timedOut = 1;
                }

                if (timedOut) {
                    printf("\nTime's up! Move skipped.\nPress Enter to continue...");
                    getchar();
                    validInput = 1; // skip this move
                } else {
                    int isCorrect = 0;
                    int validKey = 1;

                    // Level 1 & 2 inputs
                    if (*peLvl < 3) {
                        if ((promptCode == 1 && (input == 'w' || input == 'W')) ||
                            (promptCode == 2 && (input == 's' || input == 'S')) ||
                            (promptCode == 3 && (input == 'a' || input == 'A')) ||
                            (promptCode == 4 && (input == 'd' || input == 'D'))) {
                            isCorrect = 1;
                        }
                    }

                    // Level 3+ inputs
                    if (*peLvl >= 3) {
                        if ((promptCode >= 1 && promptCode <= 4 && 
                             ((promptCode == 1 && input == 'w') ||
                              (promptCode == 2 && input == 's') ||
                              (promptCode == 3 && input == 'a') ||
                              (promptCode == 4 && input == 'd'))) ||
                            (promptCode >= 9 && promptCode <= 12 &&
                             ((promptCode == 9 && input == 'W') ||
                              (promptCode == 10 && input == 'S') ||
                              (promptCode == 11 && input == 'A') ||
                              (promptCode == 12 && input == 'D')))) {
                            isCorrect = 1;
                        }
                    }

                    if (*peLvl >= 2) {
                        if ((promptCode == 5 && input == '8') ||
                            (promptCode == 6 && input == '2') ||
                            (promptCode == 7 && input == '6') ||
                            (promptCode == 8 && input == '4')) {
                            isCorrect = 1;
                        }
                    }

                    if (*peLvl >= 3) {
                        if ((promptCode == 13 && input == '7') ||
                            (promptCode == 14 && input == '9') ||
                            (promptCode == 15 && input == '1') ||
                            (promptCode == 16 && input == '3')) {
                            isCorrect = 1;
                        }
                    }

                    // check valid key
                    if (!(input == 'w' || input == 'a' || input == 's' || input == 'd' ||
                          input == 'W' || input == 'A' || input == 'S' || input == 'D' ||
                          input == '1' || input == '2' || input == '3' || input == '4' ||
                          input == '6' || input == '7' || input == '8' || input == '9')) {
                        validKey = 0;
                    }

                    if (!validKey) {
                        printf("\nInvalid input! Please press the correct keys.\nPress Enter to try again...");
                        getchar();
                    } else {
                        validInput = 1;
                        if (isCorrect) correct++;
                    }
                }
            }
        }

        double percent = (double)correct / total;

        if (*peLvl < 4) {
            if (percent == 1.0) expGained = 3;
            else if (percent >= 0.8) expGained = 2;
            else if (percent >= 0.6) expGained = 1;

            *peExp += expGained;

            int expReq;
            if (*peLvl == 1) expReq = 5;
            else if (*peLvl == 2) expReq = 10;
            else expReq = 15;

            if (*peExp >= expReq && *peLvl < 4) {
                (*peLvl)++;
                *peExp = 0;
                printf("PE Level Up!\n");
            }

            if (percent == 1.0 && rand() % 100 < 50) {
                (*ap)++;
                bonusObtained = 1;
            }
        }

        if (*peLvl == 4 && percent == 1.0 && rand() % 100 < 60) {
            (*ap) += 2;
            bonusObtained = 1;
        }
    }

    system("cls");
    printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillNextOuting);
    printf("Afternoon                                                           Next Outing Venue: %s\n", nextOutingVenue);
    printf("Venue: Home                                                         AP Remaining: %d\n", *ap);
    printf("\nMinigame: Train Physical Activity with Yor!\n");

    if (canTrain) {
        printf("Yor: Anya! That was amazing!\n");
        printf("Anya: My body hurts. Anya do not want to study tonight.\n");
    }

    printf("Game Complete!\n\n");
    printf("Total Score: %d / %d\n", correct, total);

    if (*peLvl < 4) printf("EXP Gained: %d EXP\n", expGained);

    int expReq;
    if (*peLvl == 1) expReq = 5;
    else if (*peLvl == 2) expReq = 10;
    else expReq = 15;

    if (*peLvl < 4) printf("Current EXP: %d / %d EXP\n", *peExp, expReq);

    printf("Current PE Level: %d\n", *peLvl);
    if (bonusObtained) printf("BONUS OBTAINED! Extra 1 AP acquired!\n");
    printf("Current AP: %d\n", *ap);

    printf("Press Enter to Continue...");
    getchar();
}

void dayAfternoon(int day, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int *bpDamian, int *bpBecky, int *bpHenderson, int *ap, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland, int outingsAttended) {

    char choice = '0';
    int MAX_LEVEL = 4;
    int MAX_BP = 5;
    int c, invalidExtra;
    int done = 0;

    while (!done) {
        system("cls");
        printf("Day #%-63dDays Till Next Outing: %d\n", day, *daysTillOuting);
        printf("Afternoon                                                           Next Outing Venue: %s\n", getOutingVenue(nextOuting));
        printf("Venue: Home                                                         AP Remaining: %d\n", *ap);
        printf("[1] Study Math with Loid                                            [A] Info for Loid\n");
        printf("[2] Train Physical Education with Yor                               [B] Info for Yor\n");
        printf("[3] Bond with Bond                                                  [C] Info for Bond\n");
        printf("[4] Slack Off                                                       [S] Stats\n");
        printf("                                                                    [0] Save\n");

        printf("Your Choice: ");

        int validInput = 0;
        if (scanf(" %c", &choice) == 1) {
            invalidExtra = 0; 
            while ((c = getchar()) != '\n') invalidExtra = 1;

            if (!invalidExtra) validInput = 1;
        } else {
            while ((c = getchar()) != '\n');
        }

        if (!validInput) {
            printf("\nInvalid input! Press Enter to try again...\n"); 
            getchar();
        }

        else if (choice == 'A' || choice == 'a') {
            system("cls");
            printf("Study Math with Loid Minigame Instructions\n\n");

            printf("Costs 1 AP to perform a Bond Activity.\n\n");
            printf("You will help Anya improve her Math Skills.\n\n");

            printf("The minigame shows two integers and an operation. Anya must answer correctly.\n\n");

            printf("Number of questions depends on Math Level:\n");
            printf(" Math Level 1: Addition & subtraction (1 to 999), 5 questions\n");
            printf(" Math Level 2: Add/Sub (1 to 9999) + Multiplication (1 to 20), 10 questions\n");
            printf(" Math Level 3: Add/Sub (1 to 9999) + Multiplication (1 to 50), 10 questions\n");
            printf(" Math Level MAX: Same as Level 3\n\n");

            printf("EXP gained depends on accuracy:\n");
            printf(" 60%% correct = 1 EXP\n");
            printf(" 80%% correct = 2 EXP\n");
            printf(" 100%% correct = 3 EXP + (50%% chance to NOT cost 1 AP and award +1 AP)\n\n");

            printf("EXP required to level up:\n");
            printf(" Level 1 -> 2: 5 EXP\n");
            printf(" Level 2 -> 3: 10 EXP\n");
            printf(" Level 3 -> MAX: 15 EXP\n\n");

            printf("Upon leveling up, EXP resets to 0.\n");
            printf("Math Level MAX: No EXP gained.\n");
            printf("At MAX, scoring 100%% gives a 60%% chance to NOT cost AP and award +2 AP.\n\n");

            printf("Regardless of performance, completing the minigame ends the day.\n\n");
            printf("Press Enter to return...\n");
            getchar();
        }

        else if (choice == 'B' || choice == 'b') {
            system("cls");
            printf("Train Physical Activity with Yor Minigame Instructions\n\n");

            printf("Costs 1 AP to perform a Bond Activity.\n\n");
            printf("You will help Anya improve her PE Skills.\n\n");

            printf("Yor says the moves and Anya must input the correct moves.\n");
            printf("Prompts depend on Anya's PE Level:\n\n");

            printf("PE Level 1 Prompts:\n");
			printf("Up!            ->  'w'/'W'\n");
			printf("Down!          ->  's'/'S'\n");
			printf("Left!          ->  'a'/'A'\n");
			printf("Right!         ->  'd'/'D'\n\n");

			printf("PE Level 2 Prompts:\n");
			printf("Up!            ->  'w'/'W'\n");
			printf("Down!          ->  's'/'S'\n");
			printf("Left!          ->  'a'/'A'\n");
			printf("Right!         ->  'd'/'D'\n");
			printf("North!         ->  '8'\n");
			printf("South!         ->  '2'\n");
			printf("East!          ->  '6'\n");
			printf("West!          ->  '4'\n\n");

			printf("PE Level 3 & MAX Prompts:\n");
			printf("Up!            ->  'w'\n");
			printf("Down!          ->  's'\n");
			printf("Left!          ->  'a'\n");
			printf("Right!         ->  'd'\n");
			printf("UP AHEAD!      ->  'W'\n");
			printf("BEHIND YOU!    ->  'S'\n");
			printf("TO THE LEFT!   ->  'A'\n");
			printf("TO THE RIGHT!  ->  'D'\n");
			printf("North!         ->  '8'\n");
			printf("South!         ->  '2'\n");
			printf("East!          ->  '6'\n");
			printf("West!          ->  '4'\n");
			printf("Northwest!     ->  '7'\n");
			printf("Northeast!     ->  '9'\n");
			printf("Southwest!     ->  '1'\n");
			printf("Southeast!     ->  '3'\n\n");

            printf("EXP gained depends on performance:\n");
            printf(" 60%% correct = 1 EXP\n");
            printf(" 80%% correct = 2 EXP\n");
            printf(" 100%% correct = 3 EXP + (50%% chance to NOT cost AP and award +1 AP)\n\n");

            printf("EXP needed to level up:\n");
            printf(" Level 1 -> 2: 5 EXP\n");
            printf(" Level 2 -> 3: 10 EXP\n");
            printf(" Level 3 -> MAX: 15 EXP\n\n");

            printf("At PE MAX: No EXP gained.\n");
            printf("100%% score at MAX = 60%% chance of NOT costing AP and awarding +2 AP.\n\n");

            printf("Completing the minigame always ends the day.\n\n");
            printf("Press Enter to return...\n");
            getchar();
        }

        else if (choice == 'C' || choice == 'c') {
            system("cls");
            printf("Bond Activity Universal Instructions\n\n");

            printf("Performing a Bond Activity always costs 1 AP.\n");
            printf("After bonding, Anya automatically ends the morning and proceeds to the next phase.\n\n");

            printf("Bond Activities ALWAYS have a 100%% chance to earn 1 BP.\n\n");

            printf("Reaching 5 BP with Bond awards +3 AP.\n");
            printf("After reaching 5 BP:\n");
            printf("Unlock Park Avenue Dogland.\nNo more BP can be earned.\n");
            printf("Each Bond Activity has a 50%% chance to NOT cost AP.\n");
            printf("Regardless of cost, each Bond Activity awards +2 AP.\n");
            printf("The activity still proceeds to the next gameplay phase.\n\n");

            printf("Press Enter to return...\n");
            getchar();
        }

        else if (choice == '1') {
            if (*ap > 0) {
                printf("\nLaunching Math Minigame...\nPress Enter...\n"); getchar();
                studyMinigame(mathLvl, mathExp, ap, day, *daysTillOuting, getOutingVenue(nextOuting));
                done = 1;
            } else {
                printf("\nNot enough AP!\nPress Enter...\n"); getchar();
            }
        }

        else if (choice == '2') {
            if (*ap > 0) {
                printf("\nLaunching PE Minigame...\nPress Enter...\n"); getchar();
                peMinigame(peLvl, peExp, ap, day, *daysTillOuting, getOutingVenue(nextOuting));
                done = 1;
            } else {
                printf("\nNot enough AP!\nPress Enter...\n"); getchar();
            }
        }

        else if (choice == '3') {
            int oldBP = *bpBond;
	        int result;
            int MAX_BP = 5;

		    result = attemptBond(bpBond, MAX_BP, ap, 100);

		    if (result == 1 && *bpBond > oldBP)
                printf("\nBond's BP increased to %d!\n\nPress to Slack Off...\n", *bpBond);
            else if (result == 0)
                printf("\nNo change in Bond's BP\n\nPress to Slack Off...\n\n");
            else if (result == 2)
                printf("\nLucky! AP increased. +2 AP\n\nPress to Slack Off...\n\n");
            else if (result == 3)
                printf("\nUnlucky! AP decreased. \n\nPress to Slack Off...\n\n");

            getchar();
            done = 1;
        }

        else if (choice == '4') {
            printf("\nSlack Off : Sleeping...\nYou regain 1 AP tomorrow.\nPress Enter...\n"); getchar();
            done = 1;
        }

        else if (choice == 'S' || choice == 's') {
            showStats(*mathLvl, *peLvl, *mathExp, *peExp,
                      *bpDamian, *bpBecky, *bpHenderson, *bpBond,
                      *ap, MAX_LEVEL, MAX_BP,
                      bestAnglePark, bestAngleMall, bestAngleBeach,
                      bestAngleAquarium, bestAngleMuseum,
                      bestAngleAmusement, bestAngleDogland,
                      day, outingsAttended,
                      magicNumberPark, magicNumberMall, magicNumberBeach,
                      magicNumberAquarium, magicNumberMuseum,
                      magicNumberAmusement, magicNumberDogland);
        }
        
		else if (choice == '0' || choice == '0') {
            saveGame(*mathLvl, *peLvl, *mathExp, *peExp,
         *bpDamian, *bpBecky, *bpHenderson, *bpBond,
         *ap, MAX_LEVEL, MAX_BP,
         bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium,
         bestAngleMuseum, bestAngleAmusement, bestAngleDogland,
         day, outingsAttended,
         magicNumberPark, magicNumberMall, magicNumberBeach,
         magicNumberAquarium, magicNumberMuseum,
         magicNumberAmusement, magicNumberDogland);
        }
		

        else {
            printf("\nInvalid choice! Press Enter...\n"); getchar();
        }
    }
}

void dayMorning(int day, int *ap, int *bpDamian, int *bpBecky, int *bpHenderson, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland, int outingsAttended) {

    char choice = '0';
    int MAX_LEVEL = 4;
    int MAX_BP = 5;
    int c, invalidExtra;
    int result;
    int exitLoop = 0;  // controls when the loop ends
	morningDialog(day);
    do {
        exitLoop = 0;

        system("cls");
        printf("Day #%-63dDays Till Next Outing: %d\n", day, *daysTillOuting);
        printf("Morning                                                             Next Outing Venue: %s\n", getOutingVenue(nextOuting));
        printf("Venue: Eden Academy                                                 AP Remaining: %d\n", *ap);
        printf("[1] Bond with Damian                                                [A] Info for Damian\n");
        printf("[2] Bond with Becky                                                 [B] Info for Becky\n");
        printf("[3] Bond with Mr. Henderson                                         [C] Info for Mr. Henderson\n");
        printf("[4] Go Home                                                         [S] Stats\n");
		printf("                                                                    [0] Save\n");

        printf("Your Choice: ");

        if (scanf(" %c", &choice) != 1) {
            while ((c = getchar()) != '\n');
            printf("\nInvalid input! Press Enter to try again...\n");
            getchar();
            exitLoop = 0;
        } else {
            invalidExtra = 0;
            while ((c = getchar()) != '\n') invalidExtra = 1;

            if (invalidExtra == 1) {
                printf("\nInvalid input! Press Enter to try again...\n");
                getchar();
                exitLoop = 0;
            } else if (*ap == 0 && choice != '4' && choice != 'S' && choice != 's') {
                printf("\nNot enough AP! You must choose GO HOME.\nPress Enter...\n");
                getchar();
                exitLoop = 0;
            } 
            else if (choice == '1') {
                int oldBP = *bpDamian;
                int damianChance;
                if (*peLvl == 1) {
                    damianChance = 0;
                } else if (*peLvl == 2) {
                    damianChance = 25;
                } else if (*peLvl == 3) {
                    damianChance = 50;
                } else {
                    damianChance = 75;
                }

                result = attemptBond(bpDamian, MAX_BP, ap, damianChance);

                if (result == 1 && *bpDamian > oldBP)
                    printf("\nDamian's BP increased to %d!\n\nPress to proceed to go home...\n", *bpDamian);
                else if (result == 0)
                    printf("\nNo change in Damian's BP. \n\nPress to proceed to go home...\n");
                else if (result == 2)
                    printf("\nLucky! AP increased. +2 AP\n\nPress to proceed to go home...\n");
                else if (result == 3)
                    printf("\nUnlucky! AP decreased. \n\nPress to proceed to go home...\n");

                getchar();
                exitLoop = 1;  // Automatically end morning after bonding
            }
            else if (choice == '2') {
                int oldBP = *bpBecky;
                int beckyChance = 75;

                result = attemptBond(bpBecky, MAX_BP, ap, beckyChance);

                if (result == 1 && *bpBecky > oldBP)
                    printf("\nBecky's BP increased to %d!\n\nPress to proceed to go home...\n", *bpBecky);
                else if (result == 0)
                    printf("\nNo change in Becky's BP\n\nPress to proceed to go home...\n\n");
                else if (result == 2)
                    printf("\nLucky! AP increased. +2 AP\n\nPress to proceed to go home...\n\n");
                else if (result == 3)
                    printf("\nUnlucky! AP decreased. \n\nPress to proceed to go home...\n\n");

                getchar();
                exitLoop = 1;  // Automatically end morning after bonding
            }
            else if (choice == '3') {
                int oldBP = *bpHenderson;
                int hendersonChance;
                if (*mathLvl == 1) {
                    hendersonChance = 0;
                } else if (*mathLvl == 2) {
                    hendersonChance = 50;
                } else if (*mathLvl == 3) {
                    hendersonChance = 75;
                } else {
                    hendersonChance = 100;
                }

                result = attemptBond(bpHenderson, MAX_BP, ap, hendersonChance);

                if (result == 1 && *bpHenderson > oldBP)
                    printf("\nMr. Henderson's BP increased to %d!\n\nPress to proceed to go home...\n", *bpHenderson);
                else if (result == 0)
                    printf("\nNo change in Mr. Henderson's BP.\n\nPress to proceed to go home...\n");
                else if (result == 2)
                    printf("\nLucky! AP increased. +2 AP\n\nPress to proceed to go home...\n");
                else if (result == 3)
                    printf("\nUnlucky! AP decreased. \n\nPress to proceed to go home...\n");

                getchar();
                exitLoop = 1;  // Automatically end morning after bonding
            }
            else if (choice == 'A' || choice == 'a') {
                system("cls");
                printf("Damian Desmond Bond Activity Instructions\n\n");
                printf("Costs 1 AP to perform a Bond Activity.\n\n");
                printf("After bonding, Anya automatically goes home.\n\n");
                printf("Chance to earn 1 BP depends on the PE Level:\n");
                printf(" 0%% chance at PE Level 1\n25%% chance at PE Level 2\n50%% chance at PE Level 3\n75%% chance at PE MAX\n\n");
                printf("Reaching 5 BP with Damian awards +3 AP.\nAfter reaching 5 BP:\nUnlock Berlint Mouseney Land.\nNo more BP can be earned.\n");
                printf("Each Bond Activity has a 50%% chance to NOT cost AP and award +2 AP instead.\n");
                printf("The activity still proceeds to the next gameplay phase.\n\nPress Enter to return...\n");
                getchar();
                exitLoop = 0;
            }
            else if (choice == 'B' || choice == 'b') {
                system("cls");
                printf("Becky Blackbell Bond Activity Instructions\n\n");
                printf("Costs 1 AP to perform a Bond Activity.\n\n");
                printf("After bonding, Anya automatically goes home.\n\n");
                printf("Always has a 75%% chance of earning 1 BP, regardless of any stat.\n\n");
                printf("Reaching 5 BP with Becky awards +3 AP.\nAfter reaching 5 BP:\nUnlock West Berlint Aquarium.\nNo more BP can be earned.\n");
                printf("Each Bond Activity has a 50%% chance to NOT cost AP and award +2 AP instead.\n");
                printf("The activity still proceeds to the next gameplay phase.\n\nPress Enter to return...\n");
                getchar();
                exitLoop = 0;
            }
            else if (choice == 'C' || choice == 'c') {
                system("cls");
                printf("Mr. Henderson Bond Activity Instructions\n\n");
                printf("Costs 1 AP to perform a Bond Activity.\n\n");
                printf("After bonding, Anya automatically goes home.\n\n");
                printf("Chance to earn 1 BP depends on the Math Level:\n");
                printf("  0%% chance at Math Level 1\n 50%% chance at Math Level 2\n 75%% chance at Math Level 3\n100%% chance at Math MAX\n\n");
                printf("Reaching 5 BP with Mr. Henderson awards +3 AP.\nAfter reaching 5 BP:\nUnlock Ostania Art Museum.\nNo additional BP can be earned.\n");
                printf("Each Bond Activity has a 50%% chance to NOT cost AP and award +2 AP instead.\n");
                printf("The activity still proceeds to the next gameplay phase.\n\nPress Enter to return...\n");
                getchar();
                exitLoop = 0;
            }
            else if (choice == '4') {
                printf("\nGoing home...\nPress Enter...\n");
                getchar();
                exitLoop = 1;
            }
            else if (choice == 'S' || choice == 's') {
                showStats(*mathLvl, *peLvl, *mathExp, *peExp,
                          *bpDamian, *bpBecky, *bpHenderson, *bpBond,
                          *ap, MAX_LEVEL, MAX_BP,
                          bestAnglePark, bestAngleMall, bestAngleBeach,
                          bestAngleAquarium, bestAngleMuseum,
                          bestAngleAmusement, bestAngleDogland,
                          day, outingsAttended,
                          magicNumberPark, magicNumberMall, magicNumberBeach,
                          magicNumberAquarium, magicNumberMuseum,
                          magicNumberAmusement, magicNumberDogland);
                exitLoop = 0;
            }
		else if (choice == '0' || choice == '0') {
            saveGame(*mathLvl, *peLvl, *mathExp, *peExp,
         *bpDamian, *bpBecky, *bpHenderson, *bpBond,
         *ap, MAX_LEVEL, MAX_BP,
         bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium,
         bestAngleMuseum, bestAngleAmusement, bestAngleDogland,
         day, outingsAttended,
         magicNumberPark, magicNumberMall, magicNumberBeach,
         magicNumberAquarium, magicNumberMuseum,
         magicNumberAmusement, magicNumberDogland);
        }
            
            else {
                printf("\nInvalid choice! Press Enter...\n");
                getchar();
                exitLoop = 0;
            }
        }
    } while (exitLoop == 0);

system("cls");
printf("Day #%d\n", day);
printf("Venue: Eden Academy\n\n");

printf("The afternoon sun feels warm and heavy. You rub your eyes and yawn.\n");
printf("Anya: I'm so tired...\n");
printf("Press any key to respond...\n");
getchar();

printf("Damian: Hmm... you had a long day. Let us call it early then.\n");
printf("Anya: Thanks, Damian.\n");
printf("Press any key to respond...\n");
getchar();

printf("Becky: Aww, you have been working hard! Going home sounds perfect.\n");
printf("Anya: Definitely! I need a little break.\n");
printf("Press any key to respond...\n");
getchar();

printf("Henderson: Make sure to relax and recharge. Tomorrow will be another busy day.\n");
printf("Anya: I will! Thank you, Henderson.\n");
printf("Press any key to continue to go home...\n");
getchar();

    dayAfternoon(day, daysTillOuting, nextOuting, mathLvl, peLvl, mathExp, peExp, bpBond,
                 bpDamian, bpBecky, bpHenderson, ap,
                 bestAnglePark, bestAngleMall, bestAngleBeach,
                 bestAngleAquarium, bestAngleMuseum,
                 bestAngleAmusement, bestAngleDogland,
                 magicNumberPark, magicNumberMall, magicNumberBeach,
                 magicNumberAquarium, magicNumberMuseum,
                 magicNumberAmusement, magicNumberDogland,
                 outingsAttended);
}

void memorablephoto(int day, int *ap, char *venue, int *magicNumber, int *bestAngle) {

    int skipPhotoProcess = 0;  // ***** ADDED *****

    int rolls = 5;
    int guess, lastGuess = -1;
    int closestGuess;
    int closestDiff = 1000;
    int perfectShot = 0;

    if (*bestAngle == -1) {
        closestGuess = 0;
    } else {
        closestGuess = *bestAngle;
    }

    if (*bestAngle > 0) {
        closestDiff = abs(*magicNumber - *bestAngle);
        if (closestDiff == 0) {
            system("cls");
            printf("Day #%d Outing Day: %s\n", day, venue);
            printf("Anya: Already perfected this photo! No need to waste AP.\n");
            printf("Press Enter to Continue...");
            getchar();

            skipPhotoProcess = 1; 
        }
    }

    system("cls");
    printf("Day #%d Outing Day: %s\n", day, venue);
    printf("Morning\n");
    printf("Venue: %s                                                         AP Remaining: %d\n", venue, *ap);

    if (*magicNumber == 0) {
        *magicNumber = rand() % 1000 + 1;
    }

    if (!skipPhotoProcess) {   // ***** ADDED WRAPPER *****
        while (rolls > 0 && perfectShot == 0) {
            system("cls");
            printf("Day #%d Outing Day: %s\n", day, venue);
            printf("Anya: Anya needs to get photo!\n");
            printf("Current Photo Rating: %s  Rolls: %d / 5\n", getPhotoRating(closestDiff), 6 - rolls);
            printf("Best Angle: %d\n", closestGuess);

            if (lastGuess != -1)
                printf("Last Guess: %d\n", lastGuess);
            else
                printf("Last Guess: None\n");

            printf("Enter Camera Angle (1 to 1000): ");
            if (scanf("%d", &guess) != 1) {
                printf("\nInvalid input! Please enter numbers only.\n");
                while (getchar() != '\n');
                printf("Press Enter to Continue...");
                getchar();
            } else if (guess < 1 || guess > 1000) {
                printf("\nInvalid angle! Enter 1 to 1000.\n");
                while (getchar() != '\n');
                printf("Press Enter to Continue...");
                getchar();
            } else {
                lastGuess = guess;
                int diff = abs(*magicNumber - guess);
                if (diff < closestDiff) {
                    closestDiff = diff;
                    closestGuess = guess;
                }
                rolls--;

                if (closestDiff == 0) {
                    perfectShot = 1;
                }
            }
        }
    }

    if (!skipPhotoProcess) {   // ***** ADDED *****
        *bestAngle = closestGuess;
    }

    system("cls");
    printf("Loid: Did you get the photos you needed?\n");
    printf("Yor: Amazing photos!\n");
    printf("Bond: *Borf!*\n");
    printf("Photo Rating: %s\n", getPhotoRating(closestDiff));
    printf("Closest Angle: %d\n", closestGuess);

    printf("\nPress Enter to Continue...");
    getchar();getchar();
}

void outingDayMorningPart2(int day, int *ap, int venueID, int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int *magicNumber, int *bestAngle, int MAX_BP, int* bestAnglePark, int* bestAngleMall, int* bestAngleBeach, int* bestAngleAquarium, int* bestAngleMuseum, int* bestAngleAmusement, int* bestAngleDogland, int* magicNumberPark, int* magicNumberMall, int* magicNumberBeach, int* magicNumberAquarium, int* magicNumberMuseum, int* magicNumberAmusement, int* magicNumberDogland, int outingsAttended){
    char *venueName;

    if (venueID == 1) venueName = "Park";
    else if (venueID == 2) venueName = "City Mall";
    else if (venueID == 3) venueName = "Ostania Beach";
    else if (venueID == 4) venueName = "West Berlint Aquarium";
    else if (venueID == 5) venueName = "Ostania Art Museum";
    else if (venueID == 6) venueName = "Berlint Mouseney Land";
    else if (venueID == 7) venueName = "Park Avenue Dogland";
    else venueName = "Unknown";

    char input;
    int done = 0;

    while (!done) {
        int validInput = 0;
        char c;
        int invalidExtra;

        while (!validInput) {
            system("cls");
            printf("Day #%d\n", day);
            printf("Morning\n");
            printf("Venue: %-61sAP Remaining: %d\n", venueName, *ap);

            printf("\nLoid: Anya, what should we do?\n");
            printf("Anya: Waku-waku...\n                                                                    [S] Stats\n");
            printf("[1] Take a Memorable Photo\n");
            printf("[2] Go Home\n");
            printf("Your Choice: ");

            if (scanf(" %c", &input) != 1) {
                int num;
                while ((num = getchar()) != '\n');
            } else {
                invalidExtra = 0;
                while ((c = getchar()) != '\n') invalidExtra = 1;

                if (!invalidExtra && (input == '1' || input == '2' || input == 'S' || input == 's')) {
                    validInput = 1;
                }
            }

            if (!validInput) {
                printf("\nInvalid input! Press Enter to try again...\n");
                getchar();
            }
        }

        if (input == '1') {
            if (*ap <= 0) {
                printf("\nNot enough AP! Press Enter...\n");
                getchar();
            } else if (*bestAngle > 0 && abs(*magicNumber - *bestAngle) == 0) {
                printf("\nAnya: Already perfected this photo! No need to waste AP.\n");
                printf("Press Enter to Continue...\n");
                getchar();
            } else {
                (*ap)--;
                printf("\nLaunching Memorable Photo Minigame...\nPress Enter...\n");
                getchar();
                memorablephoto(day, ap, venueName, magicNumber, bestAngle);
            }
        } else if (input == '2') {
            printf("\nGoing home...\nPress Enter...\n");
            getchar();
            outingsAttended++;
            done = 1;
        } else if (input == 'S' || input == 's') {
            showStats(mathLvl, peLvl, mathExp, peExp,
                      bpDamian, bpBecky, bpHenderson, bpBond,
                      *ap, MAX_LEVEL, MAX_BP,
                      *bestAnglePark, *bestAngleMall, *bestAngleBeach,
                      *bestAngleAquarium, *bestAngleMuseum,
                      *bestAngleAmusement, *bestAngleDogland,
                      day, outingsAttended,
                      *magicNumberPark, *magicNumberMall, *magicNumberBeach,
                      *magicNumberAquarium, *magicNumberMuseum,
                      *magicNumberAmusement, *magicNumberDogland);
        }
    }
}

int familyMeeting(int day, int park, int mall, int beach, int aquarium, int museum, int amusement, int dogland) {
    int choice = 0;
    int triedInvalid = 0;
    int validChoice = 0; // New variable to track valid input

    system("cls");
    printf("Day #%d - FAMILY MEETING\n", day);
    printf("Evening\n");

    printf("Loid: Alright, time to decide our next outing.\n");
    printf("Anya: OOTING! OOTING! ANYA KNOWS! I WANT TO SEE BIG ANIMALS!\n");
    printf("Press any key to respond...\n");
    getchar();

    printf("Yor: Anya-san, maybe we should also think about somewhere relaxing.\n");
    printf("Press any key to agree with Yor...\n");
    getchar();

    printf("Anya: Relaxing? Hmmm... okay, maybe after peanuts!\n");
    printf("Press any key to continue...\n");
    getchar();

    printf("Loid: Good points, everyone. We must choose wisely.\n");
    printf("Bond: *Borf!*\n");
    printf("Press any key to pet Bond for encouragement\n");
    getchar();

    printf("Bond: *Borf!* (Bond seems happy and ready!)\n");
    printf("Press any key to continue...\n");
    getchar();

    printf("Loid: Very well, let us review the available venues.\n");
    printf("Press any key to continue...\n");
    getchar();

    // Loop until a valid choice is made
    while (!validChoice) {
        system("cls");
        printf("Day #%d - FAMILY MEETING\n", day);
    	printf("Evening\n\n");
        printf("[1] Park\n");
        printf("[2] City Mall\n");
        printf("[3] Ostania Beach\n");

        if (aquarium) printf("[4] West Berlint Aquarium\n");
        else printf("[X] West Berlint Aquarium - LOCKED\n");

        if (museum) printf("[5] Ostania Art Museum\n");
        else printf("[X] Ostania Art Museum    - LOCKED\n");

        if (amusement) printf("[6] Berlint Mouseney Land\n");
        else printf("[X] Berlint Mouseney Land - LOCKED\n");

        if (dogland) printf("[7] Park Avenue Dogland\n");
        else printf("[X] Park Avenue Dogland   - LOCKED\n");

        if (triedInvalid) printf("\nInvalid choice! Try again.\n");

        printf("\nChoose a Venue for your Next Outing: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input
            triedInvalid = 1;
            validChoice = 0;
        } else {
            while (getchar() != '\n'); // Clear the rest of the line

            // Check if choice is valid
            if ((choice >= 1 && choice <= 3) ||
                (choice == 4 && aquarium) ||
                (choice == 5 && museum) ||
                (choice == 6 && amusement) ||
                (choice == 7 && dogland)) {
                validChoice = 1; // Valid input, exit loop
            } else {
                triedInvalid = 1;
                validChoice = 0;
            }
        }
    }

    printf("\nYou chose %s as the next outing venue!\n", getOutingVenue(choice));
    printf("Press Enter to Continue...\n");
    getchar();
    
    return choice;
}

void gameEnding(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int MAX_BP, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland) {
  
int perfectCount = 0;
  
int closestDiffPark;
if (bestAnglePark == -1) closestDiffPark = -1;
else closestDiffPark = abs(magicNumberPark - bestAnglePark);

int closestDiffMall;
if (bestAngleMall == -1) closestDiffMall = -1;
else closestDiffMall = abs(magicNumberMall - bestAngleMall);

int closestDiffBeach;
if (bestAngleBeach == -1) closestDiffBeach = -1;
else closestDiffBeach = abs(magicNumberBeach - bestAngleBeach);

int closestDiffAquarium;
if (bestAngleAquarium == -1) closestDiffAquarium = -1;
else closestDiffAquarium = abs(magicNumberAquarium - bestAngleAquarium);

int closestDiffMuseum;
if (bestAngleMuseum == -1) closestDiffMuseum = -1;
else closestDiffMuseum = abs(magicNumberMuseum - bestAngleMuseum);

int closestDiffAmusement;
if (bestAngleAmusement == -1) closestDiffAmusement = -1;
else closestDiffAmusement = abs(magicNumberAmusement - bestAngleAmusement);

int closestDiffDogland;
if (bestAngleDogland == -1) closestDiffDogland = -1;
else closestDiffDogland = abs(magicNumberDogland - bestAngleDogland);

    system("cls");
    if (closestDiffPark == 0) perfectCount++;
    if (closestDiffMall == 0) perfectCount++;
    if (closestDiffBeach == 0) perfectCount++;
    if (closestDiffAquarium == 0) perfectCount++;
    if (closestDiffMuseum == 0) perfectCount++;
    if (closestDiffAmusement == 0) perfectCount++;
    if (closestDiffDogland == 0) perfectCount++;

    system("cls");
    printf("FINAL RESULTS\n\n");

    if (perfectCount == 7) {
        printf("PERFECT ENDING!\n\n");
        printf("Anya submits an excellent project and achieves near-top ranks.\n");
        printf("She receives a Stella Star, praised by Mr. Henderson as\n");
        printf("Very Elegant.\n");
    }

    else if (perfectCount >= 3 && mathLvl == MAX_LEVEL && peLvl == MAX_LEVEL) {
        printf("NEUTRAL ENDING\n\n");
        printf("Anya submits her project, but there are better ones.\n");
        printf("She passes her exams but does not earn a Stella Star.\n");
    }

    else {
        printf("BAD ENDING\n\n");
        printf("The project of Anya is incomplete, and she fails her exams.\n");
        printf("To Loid’s dismay, she receives a Tonitrus Bolt.\n");
    }

    printf("\n");
    printf("Press Enter to exit...");
    while (getchar() != '\n');
}

void startGame() {
    int day;
    int ap = 3;
    int bpDamian = 0, bpBecky = 0, bpHenderson = 0;
    int mathLvl = 1, peLvl = 1, bpBond = 0;
    int mathExp = 0, peExp = 0;

    int daysTillOuting = 3;
    int nextOuting;

    int park = 1, mall = 1, beach = 1;
    int aquarium = 0, museum = 0, amusement = 0, dogland = 0;

    int MAX_LEVEL = 4, MAX_BP = 5;

    int magicNumberPark = 0, bestAnglePark = -1;
    int magicNumberMall = 0, bestAngleMall = -1;
    int magicNumberBeach = 0, bestAngleBeach = -1;
    int magicNumberAquarium = 0, bestAngleAquarium = -1;
    int magicNumberMuseum = 0, bestAngleMuseum = -1;
    int magicNumberAmusement = 0, bestAngleAmusement = -1;
    int magicNumberDogland = 0, bestAngleDogland = -1;

    int outingsAttended = 0;

    nextOuting = familyMeeting(0, park, mall, beach, aquarium, museum, amusement, dogland);

    for (day = 1; day <= 40; day++) {
        int outingToday;
        if (daysTillOuting == 0) {
            outingToday = 1;
        } else {
            outingToday = 0;
        }

        if (outingToday) {
            system("cls");
            printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillOuting);
            printf("Morning                                                             Next Outing Venue: %s\n", getOutingVenue(nextOuting));
            printf("Venue: Home                                                         AP Remaining: %d\n", ap);
            printf("Loid: Well Anya, I hope you have prepared for today.\n");
            printf("Anya: YEY! OOTING! OOTING! OOTING! ANYA IS GOING OOTING!\n");
            printf("Press a key to continue...\n");
            getchar();

            outingsAttended++;

            // Execute outing based on venue
            switch (nextOuting) {
                case 1: 
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberPark, &bestAnglePark, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
                case 2:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberMall, &bestAngleMall, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
                case 3:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberBeach, &bestAngleBeach, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
                case 4:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberAquarium, &bestAngleAquarium, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
                case 5:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberMuseum, &bestAngleMuseum, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
                case 6:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberAmusement, &bestAngleAmusement, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
                case 7:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                                         bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                                         &magicNumberDogland, &bestAngleDogland, MAX_BP,
                                         &bestAnglePark, &bestAngleMall, &bestAngleBeach,
                                         &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland,
                                         &magicNumberPark, &magicNumberMall, &magicNumberBeach,
                                         &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland,
                                         outingsAttended); 
                    break;
            }

            if (day != 40) {
                nextOuting = familyMeeting(day, park, mall, beach, aquarium, museum, amusement, dogland);
            }

            if (ap <= 3) {
                ap = 2;
            } else {
                ap = ap - 1;
            }

            daysTillOuting = 3;
        } 
        else {
            if (day != 1) {
                ap = ap + 1;
            }

            dayMorning(day, &ap, &bpDamian, &bpBecky, &bpHenderson, &daysTillOuting, nextOuting,
                       &mathLvl, &peLvl, &mathExp, &peExp, &bpBond,
                       bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium,
                       bestAngleMuseum, bestAngleAmusement, bestAngleDogland,
                       magicNumberPark, magicNumberMall, magicNumberBeach, magicNumberAquarium,
                       magicNumberMuseum, magicNumberAmusement, magicNumberDogland, outingsAttended);

            if (bpDamian == 5) amusement = 1;
            if (bpBecky == 5) aquarium = 1;
            if (bpHenderson == 5) museum = 1;
            if (bpBond == 5) dogland = 1;

            daysTillOuting = daysTillOuting - 1;
        }
    }
showStats(mathLvl, peLvl, mathExp, peExp,
            bpDamian, bpBecky, bpHenderson, bpBond,
            ap, MAX_LEVEL, MAX_BP,
            bestAnglePark, bestAngleMall, bestAngleBeach,
            bestAngleAquarium, bestAngleMuseum,
            bestAngleAmusement, bestAngleDogland,
            day, outingsAttended,
            magicNumberPark, magicNumberMall, magicNumberBeach,
            magicNumberAquarium, magicNumberMuseum,
            magicNumberAmusement, magicNumberDogland);
gameEnding(mathLvl, peLvl, mathExp, peExp,
            bpDamian, bpBecky, bpHenderson, bpBond,
        	MAX_LEVEL, MAX_BP,
            bestAnglePark, bestAngleMall, bestAngleBeach,
            bestAngleAquarium, bestAngleMuseum,
            bestAngleAmusement, bestAngleDogland,
            magicNumberPark, magicNumberMall, magicNumberBeach,
            magicNumberAquarium, magicNumberMuseum,
            magicNumberAmusement, magicNumberDogland);
    system("cls");
    printf("GAME OVER — 40 DAYS COMPLETE!\nPress Enter...\n");
    getchar();   
}

void displayMainMenu() {
    int choice = 0;
    int inputValid;

    do {
        system("cls");
printf("      oooooooo8 oooooooooo ooooo  oooo      ooooo  oooo      ooooooooooo  ooooooo  oooooooooo    ooooooo8 ooooooooooo oooooooooo   oooooooo8                        \n");
printf("     888         888    888  888  88          888  88         888    88 o888   888o 888    888 o888    88  888    88   888    888 888         ooo                    \n");
printf("      888oooooo  888oooo88     888              888           888ooo8   888     888 888oooo88  888    oooo 888ooo8     888oooo88   888oooooo  888                    \n");
printf("             888 888           888             88 888         888       888o   o888 888  88o   888o    88  888    oo   888  88o           888 ooo                    \n");
printf("     o88oooo888 o888o         o888o         o88o  o888o      o888o        88ooo88  o888o  88o8  888ooo888 o888ooo8888 o888o  88o8 o88oooo888  888                    \n");
printf("                                                                                                                                                                    \n");
printf("                      ooooooo  oooooooooo ooooooooooo oooooooooo       o   ooooooooooo ooooo  ooooooo  oooo   oooo                                                  \n");
printf("                    o888   888o 888    888 888    88   888    888     888  88  888  88  888 o888   888o 8888o  88                                                   \n");
printf("                    888     888 888oooo88  888ooo8     888oooo88     8  88     888      888 888     888 88 888o88                                                   \n");
printf("                    888o   o888 888        888    oo   888  88o     8oooo88    888      888 888o   o888 88   8888                                                   \n");
printf("                      88ooo88  o888o      o888ooo8888 o888o  88o8 o88o  o888o o888o    o888o  88ooo88  o88o    88                                                   \n");
printf("                                                                                                                                                                    \n");
printf(" oooooooo8 ooooooooooo ooooooooooo ooooo       ooooo            o      oooooooooo        oooooooo8 ooooooooooo ooooo  oooo ooooooooo  ooooo ooooooooooo  oooooooo8  \n");
printf("888        88  888  88  888    88   888         888            888      888    888      888        88  888  88  888    88   888    88o 888   888    88  888         \n");
printf(" 888oooooo     888      888ooo8     888         888           8  88     888oooo88        888oooooo     888      888    88   888    888 888   888ooo8     888oooooo  \n");
printf("        888    888      888    oo   888      o  888      o   8oooo88    888  88o                888    888      888    88   888    888 888   888    oo          888 \n");
printf("o88oooo888    o888o    o888ooo8888 o888ooooo88 o888ooooo88 o88o  o888o o888o  88o8      o88oooo888    o888o      888oo88   o888ooo88  o888o o888ooo8888 o88oooo888  \n");
printf("                                                                                                                                                                    \n");
printf("888888 oo 888888       oooooooo8   o8                           o8          ooooooo8                                                                                \n");
printf("888  o888    888      888        o888oo  ooooooo   oo oooooo  o888oo      o888    88   ooooooo   oo ooo oooo   ooooooooo8                                            \n");
printf("888   888    888       888oooooo  888    ooooo888   888    888 888        888    oooo  ooooo888   888 888 888 888oooooo8                                             \n");
printf("888   888    888              888 888  888    888   888        888        888o    88 888    888   888 888 888 888                                                    \n");
printf("888  o888o   888      o88oooo888   888o 88ooo88 8o o888o        888o       888ooo888  88ooo88 8o o888o888o888o  88oooo888                                            \n");
printf("888888    888888                                                                                                                                                    \n\n");
printf("888888 ooooooo 888888      ooooo                          o8                                      o8   o88                                                          \n");
printf("888  o88     888  888       888  oo oooooo    oooooooo8 o888oo oo oooooo  oooo  oooo   ooooooo  o888oo oooo   ooooooo  oo oooooo    oooooooo8                        \n");
printf("888        o888   888       888   888   888  888ooooooo  888    888    888 888   888 888     888 888    888 888     888 888   888  888ooooooo                        \n");
printf("888     o888   o  888       888   888   888          888 888    888        888   888 888         888    888 888     888 888   888          888                       \n");
printf("888  o8888oooo88  888      o888o o888o o888o 88oooooo88   888o o888o        888o88 8o  88ooo888   888o o888o  88ooo88  o888o o888o 88oooooo88                        \n");
printf("888888         888888                                                                                                                                             \n\n");
printf("888888 ooooooo 888888      ooooooooooo             o88    o8                                                                                                        \n");
printf("888  o88    888o  888       888    88  oooo   oooo oooo o888oo                                                                                                      \n");
printf("888      88888o   888       888ooo8      888o888    888  888                                                                                                        \n");
printf("888  88o    o888  888       888    oo    o88 88o    888  888                                                                                                        \n");
printf("888    88ooo88    888      o888ooo8888 o88o   o88o o888o  888o                                                                                                      \n");
printf("888888         888888                                                                                                                                               \n");

        printf("\nYour choice: ");

        inputValid = scanf("%d", &choice);
        while (getchar() != '\n');  // Clear input buffer

        if (inputValid != 1 || choice < 1 || choice > 3) {
            choice = 0;  // reset choice
            printf("Invalid choice! Try again.\n");
            system("pause");
        } else if (choice == 1) {
            startGame();
        } else if (choice == 2) {
system("cls");
printf("=== Anya's Afternoon Gameplay Instructions ===\n\n");

printf("Objective:\n");
printf("Spend afternoons improving Anya's skills, building relationships, and managing AP.\n\n");

printf("Action Points (AP):\n");
printf("- AP represents Anya's energy for activities.\n");
printf("- Each minigame or bond activity costs 1 AP.\n");
printf("- Slack off to regain 1 AP the next day.\n");
printf("- Some activities may not cost AP or may give bonus AP.\n\n");

printf("Activities:\n");
printf("1. Study Math with Loid\n");
printf("   - Costs 1 AP.\n");
printf("   - Improves Math Level via arithmetic minigames.\n");
printf("   - Correct answers award EXP. level up to increase skill.\n");
printf("   - Completing ends the day.\n\n");

printf("2. Train Physical Education with Yor\n");
printf("   - Costs 1 AP.\n");
printf("   - Improves PE Level via directional prompts.\n");
printf("   - Correct inputs award EXP. level up to increase skill.\n");
printf("   - Completing ends the day.\n\n");

printf("3. Bond with Characters\n");
printf("   - Costs 1 AP.\n");
printf("   - Each activity awards 1 BP per character.\n");
printf("   - Max 5 BP grants +3 AP and maxes bonding.\n");
printf("   - Characters and their bonding effects:\n");
printf("       * Bond      : Max 5 BP, grants +3 AP\n");
printf("       * Damian    : Max 5 BP, grants +3 AP\n");
printf("       * Becky     : Max 5 BP, grants +3 AP\n");
printf("       * Henderson : Max 5 BP, grants +3 AP\n");
printf("   - After max BP, bond activities may give bonus AP.\n");
printf("   - Bonding ends the afternoon.\n\n");

printf("4. Slack Off\n");
printf("   - Skip training and restore 1 AP tomorrow.\n");
printf("   - No EXP or BP gained.\n\n");

printf("5. Check Stats\n");
printf("   - View levels, EXP, BP, AP, and performance stats.\n");
printf("   - Does not consume AP.\n\n");

printf("Levels & EXP:\n");
printf("- Math & PE Levels: 1 -> 2 -> 3 -> MAX\n");
printf("- EXP Required: Level 1->2: 5 EXP, Level 2->3: 10 EXP, Level 3->MAX: 15 EXP\n");
printf("- At MAX Level, no EXP gained.\n");
printf("- Perfect performance may award bonus AP.\n\n");

printf("Gameplay Tips:\n");
printf("- Balance studying, PE training, and bonding to maximize stats.\n");
printf("- Check stats regularly to plan for outings.\n");
printf("- Use Slack Off strategically if AP is low.\n");
printf("- Maximize BP with characters for bonus AP before outings.\n\n");
            printf("\nPress Enter to return...\n");
            getchar();
        }

    } while (choice != 3);
}

void saveGame(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int ap, int MAX_LEVEL, int MAX_BP, 
int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, 
int daysElapsed, int outingsAttended, 
int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland)
{
    FILE *fp = fopen("savefile.txt", "w");

    if (fp == NULL) {
        printf("Error saving game!\n");
        return;
    }

    fprintf(fp, "%d\n%d\n%d\n%d\n", mathLvl, peLvl, mathExp, peExp);
    fprintf(fp, "%d\n%d\n%d\n%d\n", bpDamian, bpBecky, bpHenderson, bpBond);
    fprintf(fp, "%d\n%d\n%d\n", ap, MAX_LEVEL, MAX_BP);

    fprintf(fp, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n",
            bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium,
            bestAngleMuseum, bestAngleAmusement, bestAngleDogland);

    fprintf(fp, "%d\n%d\n", daysElapsed, outingsAttended);

    fprintf(fp, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n",
            magicNumberPark, magicNumberMall, magicNumberBeach, magicNumberAquarium,
            magicNumberMuseum, magicNumberAmusement, magicNumberDogland);
    fclose(fp);
    printf("Game saved successfully!\n");
}

void loadGame(int *mathLvl, int *peLvl, int *mathExp, int *peExp, 
              int *bpDamian, int *bpBecky, int *bpHenderson, int *bpBond, 
              int *ap, int *MAX_LEVEL, int *MAX_BP,
              int *bestAnglePark, int *bestAngleMall, int *bestAngleBeach, int *bestAngleAquarium,
              int *bestAngleMuseum, int *bestAngleAmusement, int *bestAngleDogland,
              int *daysElapsed, int *outingsAttended,
              int *magicNumberPark, int *magicNumberMall, int *magicNumberBeach, int *magicNumberAquarium,
              int *magicNumberMuseum, int *magicNumberAmusement, int *magicNumberDogland)
{
    FILE *fp = fopen("savefile.txt", "r");

    if (fp == NULL) {
        printf("No save file found!\n");
        return;
    }

    fscanf(fp, "%d", mathLvl);
    fscanf(fp, "%d", peLvl);
    fscanf(fp, "%d", mathExp);
    fscanf(fp, "%d", peExp);

    fscanf(fp, "%d", bpDamian);
    fscanf(fp, "%d", bpBecky);
    fscanf(fp, "%d", bpHenderson);
    fscanf(fp, "%d", bpBond);

    fscanf(fp, "%d", ap);
    fscanf(fp, "%d", MAX_LEVEL);
    fscanf(fp, "%d", MAX_BP);

    fscanf(fp, "%d", bestAnglePark);
    fscanf(fp, "%d", bestAngleMall);
    fscanf(fp, "%d", bestAngleBeach);
    fscanf(fp, "%d", bestAngleAquarium);
    fscanf(fp, "%d", bestAngleMuseum);
    fscanf(fp, "%d", bestAngleAmusement);
    fscanf(fp, "%d", bestAngleDogland);

    fscanf(fp, "%d", daysElapsed);
    fscanf(fp, "%d", outingsAttended);

    fscanf(fp, "%d", magicNumberPark);
    fscanf(fp, "%d", magicNumberMall);
    fscanf(fp, "%d", magicNumberBeach);
    fscanf(fp, "%d", magicNumberAquarium);
    fscanf(fp, "%d", magicNumberMuseum);
    fscanf(fp, "%d", magicNumberAmusement);
    fscanf(fp, "%d", magicNumberDogland);

    fclose(fp);
    printf("Game loaded successfully!\n");
}

int main() {
  srand(time(NULL));
    displayMainMenu();
    return 0;
}

