#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void clearScreen(){
    system("cls");
}

char *getOutingVenue(char nextOuting) {
    switch(nextOuting) {
        case 1: return "Park";
        case 2: return "City Mall";
        case 3: return "Ostania Beach";
        case 4: return "West Berlint Aquarium";
        case 5: return "Ostania Art Museum";
        case 6: return "Berlint Mouseney Land";
        case 7: return "Park Avenue Dogland";
        default: return "Unknown Venue"; // handles all other values
    }
}

int getMathExpNeeded(int lvl){
    if (lvl == 1) return 5;
    else if (lvl == 2) return 10;
    else if (lvl == 3) return 15;
    else return 999999;
}

int getPeExpNeeded(int lvl){
    if (lvl == 1) return 5;
    else if (lvl == 2) return 10;
    else if (lvl == 3) return 15;
    else return 999999;
}

int attemptBond(int *bp, int maxBP, int *ap, int chancePercent){
    int roll = rand() % 100;

    if (*bp < maxBP) {
        (*ap)--;

        if (roll < chancePercent) {
            (*bp)++;
            if (*bp == maxBP) {
                *ap += 3;
            }
            return 1;
        }
        return 0;
    } else {
        int freeRoll = rand() % 100;
        if (freeRoll < 50) {
            *ap += 2;
            return 2;
        } else {
            (*ap)--;
            return 2;
        }
    }
}

void dayAfternoon(int day, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int *bpDamian, int *bpBecky, int *bpHenderson, int *ap);

void dayMorning(int day, int *ap, int *bpDamian, int *bpBecky, int *bpHenderson, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond);

char *getPhotoRating(int closestDiff){
    if (closestDiff == 0) return "PERFECT";
    else if (closestDiff <= 10) return "VERY GOOD";
    else if (closestDiff <= 100) return "OKAY";
    else return "NOT GOOD";
}

void memorablephoto(int day, int *ap, char *venue, int *magicNumber, int *bestAngle){

    int rolls = 5;
    int guess, closestGuess = *bestAngle;
    int closestDiff = 1000;

    if (*bestAngle > 0) {
        closestGuess = *bestAngle;
        closestDiff = abs(*magicNumber - closestGuess);

        if (closestDiff == 0) {
            printf("Day #%d Outing Day: %s\n", day, venue);
            printf("Anya: Already perfected this photo! No need to waste AP.\n");
            printf("Press any key to continue...");
            getchar(); getchar();
            return;
        }
    }

    system("cls");
    printf("Day #%d Outing Day: %s\n", day, venue);
    printf("Morning\n");
    printf("Venue: %s                                                         AP Remaining: %d\n", venue, *ap);

    // Generate magic number if not set
    if (*magicNumber == 0) {
        *magicNumber = rand() % 1000 + 1; // 1-1000
    }

    while (rolls > 0) {
        printf("\nAnya: Anya needs to get photo!\n");
        printf("Current Photo Rating: %s  Rolls: %d / 5\n", getPhotoRating(closestDiff), 6 - rolls);
        printf("Best Angle: %d\n", closestGuess);
        printf("Enter Camera Angle (1 – 1000): ");

        if (scanf("%d", &guess) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (guess < 1 || guess > 1000) {
            printf("Invalid angle! Enter 1–1000.\n");
            continue;
        }

        int diff = abs(*magicNumber - guess);
        if (diff < closestDiff) {
            closestDiff = diff;
            closestGuess = guess;
        }

        rolls--;

        if (closestDiff == 0) {
            printf("\nAnya: PERFECT SHOT!\n");
            break;
        }
    }

    *bestAngle = closestGuess;

    printf("\nLoid: Did you get the photos you needed?\n");
    printf("Yor: Amazing photos!\n");
    printf("Bond: *Borf!*\n");
    printf("Photo Rating: %s\n", getPhotoRating(closestDiff));
    printf("Closest Angle: %d\n", closestGuess);

    printf("\nPress any key to continue...");
    getchar(); getchar();
}

void showStats(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond,int ap, int MAX_LEVEL){
    clearScreen();
    printf("====== STATS ======\n\n");

    if (bpDamian != -1) printf("BP Damian: %d\n", bpDamian);
    if (bpBecky != -1) printf("BP Becky: %d\n", bpBecky);
    if (bpHenderson != -1) printf("BP Henderson: %d\n", bpHenderson);

    printf("Math Level: %d (EXP: %d/%d)\n",
        mathLvl, mathExp,
        (mathLvl < MAX_LEVEL) ? getMathExpNeeded(mathLvl) : 0);

    printf("PE Level: %d (EXP: %d/%d)\n",
        peLvl, peExp,
        (peLvl < MAX_LEVEL) ? getPeExpNeeded(peLvl) : 0);

    printf("Bond Forger BP: %d\n", bpBond);
    printf("AP: %d\n", ap);

    printf("\nPress Enter to Go Back...\n");
    getchar(); getchar();
}

void outingDayMorningPart2(int day, int *ap, int venueID, int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int *magicNumber, int *bestAngle) {
    char *venueName;

    switch (venueID) {
        case 1: venueName = "Park"; break;
        case 2: venueName = "City Mall"; break;
        case 3: venueName = "Ostania Beach"; break;
        case 4: venueName = "West Berlint Aquarium"; break;
        case 5: venueName = "Ostania Art Museum"; break;
        case 6: venueName = "Berlint Mouseney Land"; break;
        case 7: venueName = "Park Avenue Dogland"; break;
        default: 
            printf("Invalid venue!\n"); 
            return;
    }

    char input;

    do {
        system("cls");
        printf("Day #%d\n", day);
        printf("Morning\n");
        printf("Venue: %s                                                         AP Remaining: %d\n", venueName, *ap);
        printf("\nLoid: Anya, what should we do?\n");
        printf("Anya: Waku-waku...\n\n");

        printf("[1] Take a Memorable Photo\n");
        printf("[2] Go Home\n");
        printf("[S] Stats\n");
        printf("Your Choice: ");
        scanf(" %c", &input);

        if (input == '1') {
            if (*ap > 0) {
                (*ap)--;
                printf("\nLaunching Memorable Photo Minigame...\nPress Enter...\n");
                getchar(); getchar();
                memorablephoto(day, ap, venueName, magicNumber, bestAngle);
            } else {
                printf("\nNot enough AP! Press Enter...\n");
                getchar(); getchar();
            }
        } else if (input == '2') {
            printf("\nGoing home...\nPress Enter...\n");
            getchar(); getchar();
            return;
        } else if (input == 'S' || input == 's') {
            showStats(mathLvl, peLvl, mathExp, peExp,
                      bpDamian, bpBecky, bpHenderson,
                      bpBond, *ap, MAX_LEVEL);
        } else {
            printf("\nInvalid choice! Press Enter...\n");
            getchar(); getchar();
        }

    } while (1);
}

int familyMeeting(int day, int park, int mall, int beach, int aquarium, int museum, int amusement, int dogland){
    int choice = 0;
    int triedInvalid = 0;

    clearScreen();
    printf("Day #%d - FAMILY MEETING\n", day);
    printf("Afternoon\n");

    printf("Loid: Alright, time to decide our next outing.\n");
    printf("Anya: OOTING! OOTING! ANYA KNOWS! I WANT TO SEE BIG ANIMALS!\n");
    printf("Press any key to respond...\n");
    getchar(); getchar();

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

    while (1) {
        clearScreen();
        printf("Day #%d - FAMILY MEETING\n", day);

        printf("[1] Park\n");
        printf("[2] City Mall\n");
        printf("[3] Ostania Beach\n");

        printf(aquarium ? "[4] West Berlint Aquarium\n" :
                          "[X] West Berlint Aquarium - LOCKED\n");

        printf(museum ? "[5] Ostania Art Museum\n" :
                        "[X] Ostania Art Museum    - LOCKED\n");

        printf(amusement ? "[6] Berlint Mouseney Land\n" :
                           "[X] Berlint Mouseney Land - LOCKED\n");

        printf(dogland ? "[7] Park Avenue Dogland\n" :
                         "[X] Park Avenue Dogland   - LOCKED\n");

        if (triedInvalid)
            printf("\nInvalid choice! Try again.\n");

        printf("\nChoose a Venue for your Next Outing: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n' && !feof(stdin)); 
            triedInvalid = 1;
            continue; 
        }

        while (getchar() != '\n' && !feof(stdin));

        if ((choice >= 1 && choice <= 3) ||
            (choice == 4 && aquarium) ||
            (choice == 5 && museum) ||
            (choice == 6 && amusement) ||
            (choice == 7 && dogland)) {
            break; // VALID ? exit loop
        }

        triedInvalid = 1; // INVALID ? show message next loop
    }

    printf("\nYou chose %s as the next outing venue!\n", getOutingVenue(choice));
    printf("Press Enter to Continue...\n");
    getchar();

    return choice;
}

void studyMinigame(int *mathLvl, int *mathExp, int *ap, int day, int daysTillOuting, char *nextVenue){
    if (*ap <= 0) {
        printf("\nNot enough AP to study Math!\nPress Enter...\n");
        getchar(); getchar();
        return;
    }

    (*ap)--; // Deduct 1 AP immediately for choosing study minigame

    int correct = 0;
    int i, total, a, b, ans;
    char op;

    total = (*mathLvl == 1) ? 5 : 10;

    for (i = 0; i < total; i++) {
        clearScreen(); // Clear screen for each question

        // Display day info and AP
        printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillOuting);
        printf("Afternoon                                                           Next Outing Venue: %s\n", nextVenue);
        printf("Venue: Home                                                         AP Remaining: %d\n", *ap);

        printf("Minigame: Studying with Loid!\n");
        printf("Question #%d of %d\n", i + 1, total);

        // Generate question based on level
        if (*mathLvl == 1) { // Level 1: + / -
            a = rand() % 999 + 1;
            b = rand() % 999 + 1;
            op = (rand() % 2 == 0) ? '+' : '-';
        } else if (*mathLvl == 2) { // Level 2: + / - / *
            int choice = rand() % 3;
            if (choice == 0) { a = rand() % 9999 + 1; b = rand() % 9999 + 1; op = '+'; }
            else if (choice == 1) { a = rand() % 9999 + 1; b = rand() % 9999 + 1; op = '-'; }
            else { a = rand() % 20 + 1; b = rand() % 20 + 1; op = '*'; }
        } else { // Level 3 & MAX: + / - / *
            int choice = rand() % 3;
            if (choice == 0) { a = rand() % 9999 + 1; b = rand() % 9999 + 1; op = '+'; }
            else if (choice == 1) { a = rand() % 9999 + 1; b = rand() % 9999 + 1; op = '-'; }
            else { a = rand() % 50 + 1; b = rand() % 50 + 1; op = '*'; }
        }

        printf("Loid: What is %d %c %d? ", a, op, b);
        scanf("%d", &ans);

        int correctAns = (op == '+') ? a + b : (op == '-') ? a - b : a * b;
        if (ans == correctAns) correct++;
    }

    // Calculate EXP & bonus
    double scorePercent = (double)correct / total;
    int expGained = 0;

    if (*mathLvl < 4) {
        if (scorePercent == 1.0) expGained = 3;
        else if (scorePercent >= 0.8) expGained = 2;
        else if (scorePercent >= 0.6) expGained = 1;

        *mathExp += expGained;

        // Check level up
        int expToLevel = (*mathLvl == 1) ? 5 : (*mathLvl == 2) ? 10 : 15;
        if (*mathLvl < 3 && *mathExp >= expToLevel) {
            (*mathLvl)++;
            *mathExp = 0;
            printf("Math Level Up!\n");
        }

        // 50% chance for bonus AP
        if ((rand() % 100) < 50) {
            (*ap)++;
            printf("Lucky! AP did not decrease and you gained +1 AP!\n");
        }
    } else { // MAX level
        if (scorePercent == 1.0 && (rand() % 100) < 60) {
            (*ap) += 2;
            printf("Perfect score at MAX Level! AP did not decrease and +2 AP gained!\n");
        }
    }

    // Display results
    clearScreen();
    printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillOuting);
    printf("Afternoon                                                           Next Outing Venue: %s\n", nextVenue);
    printf("Current AP: %d\n\n", *ap);

    printf("Minigame: Studying with Loid!\n");
    printf("Loid: Excellent work, Anya! You could do better next time.\n");
    printf("Anya: Anya smart! Anya getting good! Waku waku!!!!!\n");
    printf("Game Complete!\n\n");
    printf("Total Score: %d / %d\n", correct, total);

    if (*mathLvl < 4) {
        int expToLevel = (*mathLvl == 1) ? 5 : (*mathLvl == 2) ? 10 : 15;
        printf("EXP Gained: %d EXP\n", expGained);
        printf("Current EXP: %d / %d EXP (To Level Up)\n", *mathExp, expToLevel);
    }

    printf("Current Math Level: %d\n", *mathLvl);
    printf("Current AP: %d\n", *ap);
    printf("Press Enter to continue...\n");
    getchar(); getchar();
}

void peMinigame(int *peLvl, int *peExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue){
    if (*ap <= 0) {
        printf("\nNot enough AP to train PE!\nPress Enter...\n");
        getchar(); getchar();
        return;
    }

    (*ap)--; // Deduct 1 AP immediately for choosing PE minigame

    int total = 10;
    int correct = 0;
    int promptCode;
    int i;
    char input;
    int expGained = 0;
    int bonusObtained = 0;

    for (i = 0; i < total; i++) {
        clearScreen();

        printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillNextOuting);
        printf("Afternoon                                                           Next Outing Venue: %s\n", nextOutingVenue);
        printf("Venue: Home                                                         AP Remaining: %d\n", *ap);

        printf("Minigame: Train Physical Activity with Yor!\n");
        printf("Current PE Level: Level %d\n", *peLvl);
        printf("Move #%d of %d\n", i + 1, total);

        if (*peLvl == 1) promptCode = rand() % 4 + 1;
        else if (*peLvl == 2) promptCode = rand() % 8 + 1;
        else promptCode = rand() % 16 + 1;

        if (promptCode == 1) printf("Yor: Anya-san, Up!\n");
        else if (promptCode == 2) printf("Yor: Anya-san, Down!\n");
        else if (promptCode == 3) printf("Yor: Anya-san, Left!\n");
        else if (promptCode == 4) printf("Yor: Anya-san, Right!\n");
        if (*peLvl >= 2) {
            if (promptCode == 5) printf("Yor: Anya-san, North!\n");
            else if (promptCode == 6) printf("Yor: Anya-san, South!\n");
            else if (promptCode == 7) printf("Yor: Anya-san, East!\n");
            else if (promptCode == 8) printf("Yor: Anya-san, West!\n");
        }
        if (*peLvl >= 3) {
            if (promptCode == 9) printf("Yor: UP AHEAD!\n");
            else if (promptCode == 10) printf("YOR: BEHIND YOU!\n");
            else if (promptCode == 11) printf("Yor: TO THE LEFT!\n");
            else if (promptCode == 12) printf("Yor: TO THE RIGHT!\n");
            else if (promptCode == 13) printf("Yor: Northwest!\n");
            else if (promptCode == 14) printf("Yor: Northeast!\n");
            else if (promptCode == 15) printf("Yor: Southwest!\n");
            else if (promptCode == 16) printf("Yor: Southeast!\n");
        }

        printf("Anya: Anya goes...\n(Action): ");
        scanf(" %c", &input);

        int isCorrect = 0;
        if ((promptCode == 1 && (input == 'w' || input == 'W')) ||
            (promptCode == 2 && (input == 's' || input == 'S')) ||
            (promptCode == 3 && (input == 'a' || input == 'A')) ||
            (promptCode == 4 && (input == 'd' || input == 'D'))) isCorrect = 1;

        if (*peLvl >= 2) {
            if ((promptCode == 5 && input == '8') || 
                (promptCode == 6 && input == '2') ||
                (promptCode == 7 && input == '6') ||
                (promptCode == 8 && input == '4')) isCorrect = 1;
        }
        if (*peLvl >= 3) {
            if ((promptCode == 9 && input == 'W') ||
                (promptCode == 10 && input == 'S') ||
                (promptCode == 11 && input == 'A') ||
                (promptCode == 12 && input == 'D') ||
                (promptCode == 13 && input == '7') ||
                (promptCode == 14 && input == '9') ||
                (promptCode == 15 && input == '1') ||
                (promptCode == 16 && input == '3')) isCorrect = 1;
        }

        if (isCorrect) correct++;
    }

    double percent = (double)correct / total;
    if (*peLvl < 4) {
        if (percent == 1.0) expGained = 3;
        else if (percent >= 0.8) expGained = 2;
        else if (percent >= 0.6) expGained = 1;
        *peExp += expGained;

        int expReq = (*peLvl == 1) ? 5 : (*peLvl == 2) ? 10 : 15;
        if (*peExp >= expReq && *peLvl < 3) {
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

    // FINAL SUMMARY
    clearScreen();
    printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillNextOuting);
    printf("Afternoon                                                           Next Outing Venue: %s\n", *nextOutingVenue);
    printf("Venue: Home                                                         AP Remaining: %d\n", *ap);

    printf("Minigame: Train Physical Activity with Yor!\n");
    printf("Yor: Anya-san! That was amazing! You are such a diligent individual!\n");
    printf("Anya: ...A-anya’s body hurts. Anya don’t want to study tonight…\n");
    printf("Game Complete!\n");
    printf("Total Score: %d / %d\n", correct, total);
    if (*peLvl < 4) printf("EXP Gained: %d EXP\n", expGained);
    int expReq = (*peLvl == 1) ? 5 : (*peLvl == 2) ? 10 : 15;
    if (*peLvl < 4) printf("Current EXP: %d / %d EXP (To Level Up)\n", *peExp, expReq);
    printf("Current PE Level: %d\n", *peLvl);
    if (bonusObtained) printf("BONUS OBTAINED! Extra 1 AP acquired!\n");
    printf("Current AP: %d\n", *ap);

    printf("Press a key to continue...");
    getchar(); getchar();
}

void dayAfternoon(int day, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int *bpDamian, int *bpBecky, int *bpHenderson, int *ap){
    char choice = '0';
    int MAX_LEVEL = 4;
    int MAX_BP = 5;

    do {
        clearScreen();
        printf("Day #%d                                                              Days Till Next Outing: %d\n", day, *daysTillOuting);
        printf("Afternoon                                                           Next Outing Venue: %s\n", getOutingVenue(nextOuting));
        printf("Venue: Home                                                         AP Remaining: %d\n", *ap);

        printf("[1] Study Math with Loid                                            [A] Info for Loid\n");
        printf("[2] Train Physical Education with Yor                               [B] Info for Yor\n");
        printf("[3] Bond with Bond                                                  [C] Info for Bond\n");
        printf("[4] Slack Off                                                       [S] Stats\n");
        printf("Your Choice: ");

        if (scanf(" %c", &choice) != 1) { while (getchar() != '\n'); continue; }

        if (choice == '1') {
            if (*ap > 0) {
            	printf("\nLaunching Math Minigame...\nPress Enter...\n");
                getchar(); getchar();
                studyMinigame(mathLvl, mathExp, ap, day, *daysTillOuting, getOutingVenue(nextOuting));
                return;
            } else {
                printf("\nNot enough AP!\nPress Enter...\n");
                getchar(); getchar();
            }

        } else if (choice == '2') {
            if (*ap > 0) {
            	printf("\nLaunching PE Minigame...\nPress Enter...\n");
                getchar(); getchar();
                peMinigame(peLvl, peExp, ap, day, *daysTillOuting, getOutingVenue(nextOuting));
                return;
            } else {
                printf("\nNot enough AP!\nPress Enter...\n");
                getchar(); getchar();
            }

        } else if (choice == '3') {
            if (*ap == 0) {
                printf("\nNot enough AP!\nPress Enter...\n");
                getchar(); getchar();
            } else {
                int result = attemptBond(bpBond, MAX_BP, ap, 100);
                if (result == 1 || result == 0) {
                    printf("\nAP Remaining: %d\nPress Enter...\n", *ap);
                    getchar(); getchar();
                } else if (result == 2) {
                    printf("\nBond Forger maxed! AP: %d\nPress Enter...\n", *ap);
                    getchar(); getchar();
                    return;
                }
            }

        } else if (choice == '4') {
            printf("\nSlack Off – Sleeping...\nYou regain 1 AP tomorrow.\nPress Enter...\n");
            getchar(); getchar();

        } else if (choice == 'S') {
            showStats(*mathLvl, *peLvl, *mathExp, *peExp, *bpDamian, *bpBecky, *bpHenderson, *bpBond, *ap, MAX_LEVEL);

        } else {
            printf("\nInvalid choice!\nPress Enter...\n");
            getchar(); getchar();
        }

    } while (choice != '4');
}

void dayMorning(int day, int *ap, int *bpDamian, int *bpBecky, int *bpHenderson, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond){
    char choice = '0';
    int MAX_LEVEL = 4;
    int MAX_BP = 5;

    do {
        clearScreen();
        printf("Day #%d                                                              Days Till Next Outing: %d\n", day, *daysTillOuting);
        printf("Morning                                                             Next Outing Venue: %s\n", getOutingVenue(nextOuting));
        printf("Venue: Eden Academy                                                 AP Remaining: %d\n", *ap);
        printf("[1] Bond with Damian                                                [A] Info for Damian\n");
        printf("[2] Bond with Becky                                                 [B] Info for Becky\n");
        printf("[3] Bond with Mr. Henderson                                         [C] Info for Mr. Henderson\n");
        printf("[4] Go Home                                                         [S] Stats\n");
        printf("Your Choice: ");

        if (scanf(" %c", &choice) != 1) { while (getchar() != '\n'); continue; }

        if (*ap == 0 && choice != '4' && choice != 'S') {
            printf("\nNot enough AP! You must choose GO HOME.\nPress Enter...\n");
            getchar(); getchar();
            continue;
        }

        if (choice == '1') {
            if (*bpDamian >= MAX_BP) {
                printf("\nDamian's BP is already maxed! Cannot bond further.\nPress Enter...\n");
                getchar(); getchar();
                continue;
            }

            int oldBP = *bpDamian;
            int bondValue = 0;
            if (*peLvl == 2) bondValue = 25;
            else if (*peLvl == 3) bondValue = 50;
            else if (*peLvl == 4) bondValue = 75;

            attemptBond(bpDamian, MAX_BP, ap, bondValue);
            if (*bpDamian > oldBP)
                printf("\nDamian's BP increased to %d!\n", *bpDamian);
            else
                printf("\nNo change in Damian's BP.\n");
            printf("AP Remaining: %d\nPress Enter...\n", *ap);
            getchar(); getchar();

        } else if (choice == '2') {
            if (*bpBecky >= MAX_BP) {
                printf("\nBecky's BP is already maxed! Cannot bond further.\nPress Enter...\n");
                getchar(); getchar();
                continue;
            }

            int oldBP = *bpBecky;
            attemptBond(bpBecky, MAX_BP, ap, 75);
            if (*bpBecky > oldBP)
                printf("\nBecky's BP increased to %d!\n", *bpBecky);
            else
                printf("\nNo change in Becky's BP.\n");
            printf("AP Remaining: %d\nPress Enter...\n", *ap);
            getchar(); getchar();

        } else if (choice == '3') {
            if (*bpHenderson >= MAX_BP) {
                printf("\nMr. Henderson's BP is already maxed! Cannot bond further.\nPress Enter...\n");
                getchar(); getchar();
                continue;
            }

            int oldBP = *bpHenderson;
            int bondValue = 0;
            if (*mathLvl == 2) bondValue = 50;
            else if (*mathLvl == 3) bondValue = 75;
            else if (*mathLvl == 4) bondValue = 100;

            attemptBond(bpHenderson, MAX_BP, ap, bondValue);
            if (*bpHenderson > oldBP)
                printf("\nMr. Henderson's BP increased to %d!\n", *bpHenderson);
            else
                printf("\nNo change in Mr. Henderson's BP.\n");
            printf("AP Remaining: %d\nPress Enter...\n", *ap);
            getchar(); getchar();

        } else if (choice == '4') {
            printf("\nGoing home...\nPress Enter...\n");
            getchar(); getchar();
            break;

        } else if (choice == 'S') {
            showStats(*mathLvl, *peLvl, *mathExp, *peExp,
                      *bpDamian, *bpBecky, *bpHenderson,
                      *bpBond, *ap, MAX_LEVEL);

        } else {
            printf("\nInvalid choice!\nPress Enter...\n");
            getchar(); getchar();
        }

    } while (choice != '4');

    dayAfternoon(day, daysTillOuting, nextOuting, mathLvl, peLvl, mathExp, peExp, bpBond, bpDamian, bpBecky, bpHenderson, ap);
}

void startGame() {
    int day;
    int ap = 3;
    int bpDamian = 0, bpBecky = 0, bpHenderson = 0;
    int mathLvl = 1, peLvl = 1, bpBond = 0;
    int mathExp = 0, peExp = 0;

    int daysTillOuting = 3; // counts down to outing day; outing occurs when this == 0
    int nextOuting;

    int park = 1, mall = 1, beach = 1;
    int aquarium = 0, museum = 0, amusement = 0, dogland = 0;
    int MAX_LEVEL = 4;
    int magicNumberPark = 0;
	int bestAnglePark = 0;
	
    nextOuting = familyMeeting(0, park, mall, beach, aquarium, museum, amusement, dogland);

    for (day = 1; day <= 40; day++) {

        // Check if today is outing day
        if (daysTillOuting == 0) {
            clearScreen();
            printf("Day #%d                                                              Days Till Next Outing: %d\n", day, daysTillOuting);
            printf("Morning Next                                                        Next Outing Venue: %s\n", getOutingVenue(nextOuting));
            printf("Venue: Home                                                         AP Remaining: %d\n", ap);
            printf("Loid: Well Anya, I hope you have prepared for today.\n");
            printf("Anya: YEY! OOTING! OOTING! OOTING! ANYA IS GOING OOTING!\n");
            printf("Yor: A-anya san, don’t forget your bag!\n");
            printf("Bond: *Borf*\n");
            printf("Anya: Anya will bring Mr. Penguin, and Anya wants peanuts.\n");
            printf("Loid: I don’t think we’ll need those…\n");
            printf("Anya: OOTING! OOTING! Mr. Penguin goes to OOTING! OOTING!\n");
            printf("Yor: I think Anya-san will be fine, Loid-san.\n");
            printf("Loid: Seems like it.\n");
            printf("Anya: OOTING! OOTING!\n");
            printf("Press a key to continue...\n");
            getchar(); getchar();

            // Pass venue as integer ID now
			outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp,
                      bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL,
                      &magicNumberPark, &bestAnglePark);
            // Schedule next outing
			if (day != 40) {
    		nextOuting = familyMeeting(day, park, mall, beach, aquarium, museum, amusement, dogland);
					}
			if (ap <= 3) {
			ap = 2;}
			else if (ap > 3){
			ap--;}
			
            daysTillOuting = 3;
            continue;
        }

        // Normal day
        if (day != 1) ap++; // gain 1 AP

        dayMorning(day, &ap, &bpDamian, &bpBecky, &bpHenderson,
                   &daysTillOuting, nextOuting,
                   &mathLvl, &peLvl, &mathExp, &peExp, &bpBond);

        // Unlock locations immediately after BP gains
        if (bpDamian == 5) amusement = 1;       // Damian max BP unlocks Aquarium
        if (bpBecky == 5) aquarium = 1;          // Becky max BP unlocks Museum
        if (bpHenderson == 5) museum = 1;        // Henderson max BP unlocks Amusement Park
        if (bpBond == 5) dogland = 1;            // Bond Forger max BP unlocks Dogland

        // Decrement outing countdown at the end of the day
        daysTillOuting--;
    }
	clearScreen();
    printf("GAME OVER — 40 DAYS COMPLETE!\nPress Enter...\n");
    getchar(); getchar();
}

void displayMainMenu(){
    int choice = 0;

    do {
        clearScreen();
        printf("=== SPY X FORGERS: OPERATION STELLAR STUDIES ===\n");
        printf("[1] Start Game\n");
        printf("[2] Instructions\n");
        printf("[3] Exit\n");
        printf("Your choice: ");
        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); continue; }

        if (choice == 1) {
            startGame();
        } else if (choice == 2) {
            clearScreen();
            printf("INSTRUCTIONS:\n");
            printf("- Use AP to bond in school.\n");
            printf("- Afternoon lets you train or play.\n");
            printf("- AP resets every morning (+1 AP, no max).\n");
            printf("- A family meeting happens every 4 days to choose next outing.\n");
            printf("- Math/PE level max is 4. EXP to level up: L1->5, L2->10, L3->15.\n");
            printf("- BP mechanics:\n");
            printf("  * Damian: depends on PE level (L1=0%%, L2=25%%, L3=50%%, L4=75%%)\n");
            printf("  * Becky: 75%% chance always\n");
            printf("  * Henderson: depends on Math level (L1=0%%, L2=50%%, L3=75%%, L4=100%%)\n");
            printf("  * Bond Forger: 100%% chance always\n");
            printf("- Reaching 5 BP for an individual awards +3 AP.\n");
            printf("- Bonding an already-5-BP character: 50%% chance of not costing an AP + awards +2 AP; otherwise it costs AP normally. Doing so proceeds to the next phase immediately.\n");
            printf("Press Enter...\n");
            getchar(); getchar();
        }

    } while (choice != 3);
}

void gameEnding(int mathLvl, int peLvl, int bpDamian, int bpBecky, int bpHenderson, int bpBond) {
    int perfectScoreThreshold = 3; // Number of maxed stats for Perfect Ending
    int neutralScoreThreshold = 2; // Number of mid-to-high stats for Neutral Ending
    int score = 0;

    // Count how many stats are at max
    if (mathLvl == 4) score++;
    if (peLvl == 4) score++;
    if (bpDamian == 5) score++;
    if (bpBecky == 5) score++;
    if (bpHenderson == 5) score++;
    if (bpBond == 5) score++;

    clearScreen();
    printf("=== GAME ENDING ===\n\n");

    if (score >= perfectScoreThreshold) {
        printf("PERFECT ENDING:\n");
        printf("Anya successfully submitted her project with flying colors!\n");
        printf("Her teamwork, bonds, and hard work impressed everyone!\n");
        printf("Congratulations! You achieved the Perfect Ending!\n");
    } else if (score >= neutralScoreThreshold) {
        printf("NEUTRAL ENDING:\n");
        printf("Anya submitted her project, but some parts could have been better.\n");
        printf("She learned valuable lessons, but there is room for improvement.\n");
    } else {
        printf("BAD ENDING:\n");
        printf("Anya could not finish her project properly.\n");
        printf("Her bonds and training were lacking, and she faces some disappointment.\n");
    }

    printf("\nPress Enter to exit...\n");
    getchar(); getchar();
}

int main() {
    srand((unsigned) time(0));
    displayMainMenu();
    return 0;
}

