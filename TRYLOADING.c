/***************************************************************************
This is to certify that this project is my own work, based on my personal
efforts in studying and applying the concepts learned. I have
constructed the functions and their respective algorithms and
corresponding code by myself. The program was run, tested, and debugged
by my own efforts. I further certify that I have not copied in part or
whole or otherwise plagiarized the work of other students and/or persons.

JAMES RON BOBADILLA, DLSU ID# 12507172
***************************************************************************/

/*
Description: This program is a text-based simulation game where the player controls Anya,
a student who participates in academic and physical activities, bonds with other characters,
and takes photos during outings. The player manages Action Points (AP) to perform activities
such as studying Math, training Physical Education (PE), performing Bond Activities,
and taking memorable photos at different venues. Minigames are included to improve Math and PE
skills, and correct photo angles earn perfect shots. The game tracks experience points (EXP),
levels for Math and PE, Bond Points (BP) with characters, and the best photo angles for each venue.
The game ends with one of three possible endings (Perfect, Neutral, or Bad) based on performance
in minigames, bonding, and photo-taking activities.
Programmed by: JAMES RON BOBADILLA, S18B
Last modified: 11/24/25
Version: -
[Acknowledgements: 
- <stdio.h> <stdio.h> for standard input and output operations (cplusplus.com, n.d.). Retrieved from: https://cplusplus.com/reference/cstdio/
- <stdlib.h> for general utilities such as memory allocation and random numbers (cplusplus.com, n.d.). Retrieved from: https://cplusplus.com/reference/cstdlib/
- <time.h> for time-handling functions used in timers and seeding random values (cplusplus.com, n.d.). Retrieved from: https://cplusplus.com/reference/ctime/
- <conio.h> for console input functions like _kbhit() and _getch() (GeeksforGeeks, 2024). Retrieved from: https://www.geeksforgeeks.org/conio-h-in-c/
- <limits.h> for predefined integer limit constants such as INT_MAX (cplusplus.com, n.d.). Retrieved from: https://cplusplus.com/reference/climits/
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <limits.h>

//Functions
int timedInput(int TIME_LIMIT);
void morningDialog(int day);
char *getOutingVenue(char nextOuting);
char *getPhotoRating(int closestDiff);
int attemptBond(int *bp, int maxBP, int *ap, int chancePercent);
void showStats(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int ap, int MAX_LEVEL, int MAX_BP, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int daysElapsed, int outingsAttended, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland);
void studyMinigame(int *mathLvl, int *mathExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue);
void peMinigame(int *peLvl, int *peExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue);
void dayAfternoon(int day, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int *bpDamian, int *bpBecky, int *bpHenderson, int *ap, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland, int outingsAttended);
void dayMorning(int day, int *ap, int *bpDamian, int *bpBecky, int *bpHenderson, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland, int outingsAttended);
void memorablephoto(int day, int *ap, char *venue, int *magicNumber, int *bestAngle);
void outingDayMorningPart2(int day, int *ap, int venueID, int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int *magicNumber, int *bestAngle, int MAX_BP, int* bestAnglePark, int* bestAngleMall, int* bestAngleBeach, int* bestAngleAquarium, int* bestAngleMuseum, int* bestAngleAmusement, int* bestAngleDogland, int* magicNumberPark, int* magicNumberMall, int* magicNumberBeach, int* magicNumberAquarium, int* magicNumberMuseum, int* magicNumberAmusement, int* magicNumberDogland, int outingsAttended);
int familyMeeting(int day, int park, int mall, int beach, int aquarium, int museum, int amusement, int dogland);
void gameEnding(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int MAX_BP, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland);
void startGame();
void displayMainMenu();

int main(){ //main function for each game
  srand(time(NULL)); // Seeds the random number generator with the current time so that rand() produces different sequences each run
    displayMainMenu();// Calls the function that shows the main menu of the game and handles user interactions
    return 0;// Returns 0 to indicate the program executed successfully
}

/*
displayMainMenu
Description: Displays the main menu of the game, handles user input for starting the game, viewing instructions, or exiting
Precondition: None
@param None
@return None.
*/
void displayMainMenu(){
    int choice = 0; // Stores user's menu choice
    int inputValid;  // Flag to check if input is valid

    do {
        system("cls"); // Clears the console screen
        // Display ASCII art and game title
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
        // Display ASCII art and game title

        printf("\nYour choice: ");// Prompt user to enter a choice

        inputValid = scanf("%d", &choice); // Read input
        while (getchar() != '\n'); // Clear input buffer

        // Check if input is valid (integer 1-3)
        if (inputValid != 1 || choice < 1 || choice > 3) {
            choice = 0; // Reset choice if invalid
            printf("Invalid choice! Try again. Press enter again to choose again.\n");
            getchar(); // Wait for user to press Enter
        } 
        
		// If user chooses 1, start the game
		else if (choice == 1) {
            startGame();
        } 
		
		// If user chooses 2, show instructions
		else if (choice == 2) {
system("cls");
printf("Anya's Gameplay Instructions\n\n");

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
            getchar();// Wait for user to press Enter
        }

    } while (choice != 3); // Repeat until user chooses 3 (exit)
}

/*
startGame
Description: Runs the main game loop for 40 days, handling daily activities, AP management, bonding with characters, minigames, and outings.
Precondition: All character stats and venue variables are initialized to their starting values.
@param None
@return None.
*/
void startGame(){
    int day;
    int ap = 3; // Action points available at the start of each day
    int bpDamian = 0, bpBecky = 0, bpHenderson = 0, bpBond = 0; // Bond points with characters
    int mathLvl = 1, peLvl = 1; // Skill levels and bonding points
    int mathExp = 0, peExp = 0; // Experience points for skills

    int daysTillOuting = 3; // Countdown to the next outing
    int nextOuting;

    // Venue unlock flags
    int park = 1, mall = 1, beach = 1, aquarium = 0, museum = 0, amusement = 0, dogland = 0;

    int MAX_LEVEL = 4, MAX_BP = 5; // Maximum skill level and bond points

	// Magic numbers and best angles for each venue
    int magicNumberPark = 0, bestAnglePark = -1;
    int magicNumberMall = 0, bestAngleMall = -1;
    int magicNumberBeach = 0, bestAngleBeach = -1;
    int magicNumberAquarium = 0, bestAngleAquarium = -1;
    int magicNumberMuseum = 0, bestAngleMuseum = -1;
    int magicNumberAmusement = 0, bestAngleAmusement = -1;
    int magicNumberDogland = 0, bestAngleDogland = -1;

    int outingsAttended = 0; // Tracks the number of outings attended

    nextOuting = familyMeeting(0, park, mall, beach, aquarium, museum, amusement, dogland); // Calls the familyMeeting function to determine the next outing venue
    
	// Main game loop for 40 days
    for (day = 1; day <= 40; day++) {
        // Check if today is an outing day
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

            // Execute outing logic based on venue
            switch (nextOuting) {
                case 1: 
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberPark, &bestAnglePark, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
                case 2:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberMall, &bestAngleMall, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
                case 3:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberBeach, &bestAngleBeach, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
                case 4:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberAquarium, &bestAngleAquarium, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
                case 5:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberMuseum, &bestAngleMuseum, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
                case 6:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberAmusement, &bestAngleAmusement, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
                case 7:
                    outingDayMorningPart2(day, &ap, nextOuting, mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, &magicNumberDogland, &bestAngleDogland, MAX_BP, &bestAnglePark, &bestAngleMall, &bestAngleBeach, &bestAngleAquarium, &bestAngleMuseum, &bestAngleAmusement, &bestAngleDogland, &magicNumberPark, &magicNumberMall, &magicNumberBeach, &magicNumberAquarium, &magicNumberMuseum, &magicNumberAmusement, &magicNumberDogland, outingsAttended); 
                    break;
            }

            if (day != 40) { // Do not call a family meeting when it is day 40 since the game is done
                nextOuting = familyMeeting(day, park, mall, beach, aquarium, museum, amusement, dogland);
            }
            // Adjust AP after outing
            if (ap <= 3) {
                ap = 2; //This is set to 2 since there is a +1 AP everytime a day ends so this is like 3
            } else {
                ap = ap - 1; //This is set to have -1 since there is a +1 AP everytime a day ends so this is retain the number
            }
            daysTillOuting = 3;// Reset outing countdown
        }
        // Regain AP on normal days
        else {
            if (day != 1) {
                ap = ap + 1;
            }
            // Call the dayMorning function to execute normal morning routine
            dayMorning(day, &ap, &bpDamian, &bpBecky, &bpHenderson, &daysTillOuting, nextOuting, &mathLvl, &peLvl, &mathExp, &peExp, &bpBond, bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium, bestAngleMuseum, bestAngleAmusement, bestAngleDogland, magicNumberPark, magicNumberMall, magicNumberBeach, magicNumberAquarium, magicNumberMuseum, magicNumberAmusement, magicNumberDogland, outingsAttended);
            
			// Unlock venues when bond points reach max
            if (bpDamian == 5) amusement = 1;
            if (bpBecky == 5) aquarium = 1;
            if (bpHenderson == 5) museum = 1;
            if (bpBond == 5) dogland = 1;

            daysTillOuting = daysTillOuting - 1;// Countdown to next outing
        }
    }
    
// Calling of showStats to show stats
showStats(mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, ap, MAX_LEVEL, MAX_BP, bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium, bestAngleMuseum, bestAngleAmusement, bestAngleDogland, day, outingsAttended, magicNumberPark, magicNumberMall, magicNumberBeach, magicNumberAquarium, magicNumberMuseum, magicNumberAmusement, magicNumberDogland);

// Calling of gameEnding to show the end game
gameEnding(mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, MAX_LEVEL, MAX_BP, bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium, bestAngleMuseum, bestAngleAmusement, bestAngleDogland, magicNumberPark, magicNumberMall, magicNumberBeach, magicNumberAquarium, magicNumberMuseum, magicNumberAmusement, magicNumberDogland);
    system("cls");
    printf("GAME OVER : 40 DAYS COMPLETE!\nPress Enter...\n");
    getchar();   
}

/*
familyMeeting
Description: Handles the family meeting event where the player chooses the next outing venue.
Precondition: day must be a valid positive integer so venue unlocks (park, mall, etc.)
@param day The current day number in the game.
@param park Indicates if Park is unlocked (1 = unlocked, 0 = locked).
@param mall Indicates if City Mall is unlocked (1 = unlocked, 0 = locked).
@param beach Indicates if Ostania Beach is unlocked (1 = unlocked, 0 = locked).
@param aquarium Indicates if West Berlint Aquarium is unlocked (1 = unlocked, 0 = locked).
@param museum Indicates if Ostania Art Museum is unlocked (1 = unlocked, 0 = locked).
@param amusement Indicates if Berlint Mouseney Land is unlocked (1 = unlocked, 0 = locked).
@param dogland Indicates if Park Avenue Dogland is unlocked (1 = unlocked, 0 = locked).
@return Returns the integer representing the chosen outing venue.
*/
int familyMeeting(int day, int park, int mall, int beach, int aquarium, int museum, int amusement, int dogland) {
    int choice = 0; // Player's choice of venue
    int triedInvalid = 0; // Flag to indicate an invalid input attempt
    int validChoice = 0; // Flag to track if a valid choice has been made
    
    // Clear console and display dialogue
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

    // Display available venues and their locked/unlocked status
        if (aquarium) printf("[4] West Berlint Aquarium\n");
        else printf("[X] West Berlint Aquarium - LOCKED\n");

        if (museum) printf("[5] Ostania Art Museum\n");
        else printf("[X] Ostania Art Museum    - LOCKED\n");

        if (amusement) printf("[6] Berlint Mouseney Land\n");
        else printf("[X] Berlint Mouseney Land - LOCKED\n");

        if (dogland) printf("[7] Park Avenue Dogland\n");
        else printf("[X] Park Avenue Dogland   - LOCKED\n");

        // Notify player if previous input was invalid
        if (triedInvalid) printf("\nInvalid choice! Try again.\n");

        // Prompt for choice
        printf("\nChoose a Venue for your Next Outing: ");

        // Validate numeric input
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            triedInvalid = 1;
            validChoice = 0;
        } else {
            while (getchar() != '\n');
            
            // Check if choice corresponds to a valid/unlocked venue           
            if ((choice >= 1 && choice <= 3) || (choice == 4 && aquarium) || (choice == 5 && museum) || (choice == 6 && amusement) || (choice == 7 && dogland)) {
                validChoice = 1;// Valid input, exit loop
            } else {
                triedInvalid = 1;
                validChoice = 0;
            }
        }
    }

    printf("\nYou chose %s as the next outing venue!\n", getOutingVenue(choice)); // Calls the getOutingVenue to display the next outing venue
    printf("Press Enter to Continue...\n");
    getchar();
    
    return choice; // Return the chosen venue
}

/*
outingDayMorningPart2
Description: Handles the morning outing for a given venue, allowing the player to take photos, check stats, or go home.
Precondition: day is a valid positive integer, ap points are correctly tracked, venueID corresponds to a known venue.
@param day The current day number in the game.
@param ap Pointer to player's current Action Points.
@param venueID Integer representing the venue ID.
@param mathLvl Pointer to current Math Level.
@param peLvl Pointer to current PE Level.
@param mathExp Pointer to current Math EXP.
@param peExp Pointer to current PE EXP.
@param bpDamian Pointer to Damian's bonding points.
@param bpBecky Pointer to Becky's bonding points.
@param bpHenderson Pointer to Mr. Henderson's bonding points.
@param bpBond Current bonding points with Bond.
@param MAX_LEVEL Maximum achievable skill level.
@param magicNumber Pointer to the venue's magic number for photo minigame.
@param bestAngle Pointer to the venue's best angle for photo minigame.
@param MAX_BP Maximum bonding points.
@param bestAnglePark Pointer to Park's best angle.
@param bestAngleMall Pointer to Mall's best angle.
@param bestAngleBeach Pointer to Beach's best angle.
@param bestAngleAquarium Pointer to Aquarium's best angle.
@param bestAngleMuseum Pointer to Museum's best angle.
@param bestAngleAmusement Pointer to Amusement Park's best angle.
@param bestAngleDogland Pointer to Dogland's best angle.
@param magicNumberPark Pointer to Park's magic number.
@param magicNumberMall Pointer to Mall's magic number.
@param magicNumberBeach Pointer to Beach's magic number.
@param magicNumberAquarium Pointer to Aquarium's magic number.
@param magicNumberMuseum Pointer to Museum's magic number.
@param magicNumberAmusement Pointer to Amusement Park's magic number.
@param magicNumberDogland Pointer to Dogland's magic number.
@param outingsAttended Number of outings the player has attended so far.
@return None.
*/
void outingDayMorningPart2(int day, int *ap, int venueID, int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int *magicNumber, int *bestAngle, int MAX_BP, int* bestAnglePark, int* bestAngleMall, int* bestAngleBeach, int* bestAngleAquarium, int* bestAngleMuseum, int* bestAngleAmusement, int* bestAngleDogland, int* magicNumberPark, int* magicNumberMall, int* magicNumberBeach, int* magicNumberAquarium, int* magicNumberMuseum, int* magicNumberAmusement, int* magicNumberDogland, int outingsAttended){
    char *venueName; // Hold the name of the current venue

    // Determine the venue name based on venueID
    if (venueID == 1) venueName = "Park";
    else if (venueID == 2) venueName = "City Mall";
    else if (venueID == 3) venueName = "Ostania Beach";
    else if (venueID == 4) venueName = "West Berlint Aquarium";
    else if (venueID == 5) venueName = "Ostania Art Museum";
    else if (venueID == 6) venueName = "Berlint Mouseney Land";
    else if (venueID == 7) venueName = "Park Avenue Dogland";
    else venueName = "Unknown"; // Fallback for invalid venueID

    char input; // Store the player's menu input
    int done = 0; // Flag to track when the outing session is finished

    // Loop for the outing menu
    while (!done) {
        int validInput = 0; // Flag for validating input
        char c; // Temporary variable to check extra input
        int invalidExtra; // Flag to detect additional characters after a valid input

        // Input validation loop
        while (!validInput) {
			system("cls");
            printf("Day #%d\n", day);
            printf("Morning\n");
            printf("Venue: %-61sAP Remaining: %d\n", venueName, *ap);
			// Menu display for player choice
            printf("\nLoid: Anya, what should we do? We are now here at our outing spot.\n");
            printf("Anya: Waku-waku...\n                                                                    [S] Stats\n");
            printf("[1] Take a Memorable Photo\n");
            printf("[2] Go Home\n");
            printf("Your Choice: ");
            
            // Read player's input character
            if (scanf(" %c", &input) != 1) {
                int num;
                while ((num = getchar()) != '\n'); // Clear invalid input from buffer
            } else {
                invalidExtra = 0;
                while ((c = getchar()) != '\n') invalidExtra = 1; // Check if extra characters were typed

                if (!invalidExtra && (input == '1' || input == '2' || input == 'S' || input == 's')) {
                    validInput = 1; // Input is valid, exit inner loop
                }
            }
            
            // Handle invalid input
            if (!validInput) {
                printf("\nInvalid input! Press Enter to try again...\n");
                getchar();
            }
        }
		// Menu choices
        if (input == '1') { // Take a Memorable Photo
            if (*ap <= 0) { // Check if player has enough AP
                printf("\nNot enough AP! Press Enter...\n");
                getchar();
            } else if (*bestAngle > 0 && abs(*magicNumber - *bestAngle) == 0) { // Already perfected
                printf("\nAnya: Already perfected this photo! No need to waste AP.\n");
                printf("Press Enter to Continue...\n");
                getchar();
            } else { // Proceed with the photo minigame
                (*ap)--; // Deduct AP
                printf("\nLaunching Memorable Photo Minigame...\nPress Enter...\n");
                getchar();
                memorablephoto(day, ap, venueName, magicNumber, bestAngle); // Call memorablephoto for guessing game minigame
            }
        } else if (input == '2') { // Go Home
            printf("\nGoing home...\nPress Enter...\n");
            getchar();
            outingsAttended++; // Increment outing counter
            done = 1; // Exit main outing loop
        } else if (input == 'S' || input == 's') { // Show Stats
            showStats(mathLvl, peLvl, mathExp, peExp, bpDamian, bpBecky, bpHenderson, bpBond, *ap, MAX_LEVEL, MAX_BP, *bestAnglePark, *bestAngleMall, *bestAngleBeach, *bestAngleAquarium, *bestAngleMuseum, *bestAngleAmusement, *bestAngleDogland, day, outingsAttended, *magicNumberPark, *magicNumberMall, *magicNumberBeach, *magicNumberAquarium, *magicNumberMuseum, *magicNumberAmusement, *magicNumberDogland);
        }
    }
}

/*
dayMorning
Description: Handles the morning activities at Eden Academy, including bonding with characters, checking stats, or going home.
Precondition: All pointer parameters must be valid and point to properly initialized variables. The day parameter must be greater than 1. 
@param day The current day number in the game.
@param ap Pointer to player's current Action Points.
@param bpDamian Pointer to Damian's bonding points.
@param bpBecky Pointer to Becky's bonding points.
@param bpHenderson Pointer to Mr. Henderson's bonding points.
@param daysTillOuting Pointer to days remaining until the next outing.
@param nextOuting ID of the next outing venue.
@param mathLvl Pointer to current Math Level.
@param peLvl Pointer to current PE Level.
@param mathExp Pointer to current Math EXP.
@param peExp Pointer to current PE EXP.
@param bpBond Pointer to Bond's bonding points.
@param bestAnglePark Best photo angle achieved, displayed in stats.
@param bestAngleMall Best photo angle achieved, displayed in stats.
@param bestAngleBeach Best photo angle achieved, displayed in stats.
@param bestAngleAquarium Best photo angle achieved, displayed in stats.
@param bestAngleMuseum Best photo angle achieved, displayed in stats.
@param bestAngleAmusement Best photo angle achieved, displayed in stats.
@param bestAngleDogland Best photo angle achieved, displayed in stats.
@param magicNumberPark Magic number for venue's photo minigame.
@param magicNumberMall Magic number for venue's photo minigame.
@param magicNumberBeach Magic number for venue's photo minigame.
@param magicNumberAquarium Magic number for venue's photo minigame.
@param magicNumberMuseum Magic number for venue's photo minigame.
@param magicNumberAmusement Magic number for venue's photo minigame.
@param magicNumberDogland Magic number for venue's photo minigame.
@param outingsAttended Number of outings attended so far.
@return None.
*/
void dayMorning(int day, int *ap, int *bpDamian, int *bpBecky, int *bpHenderson, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland, int outingsAttended) {
    char choice = '0'; // Stores user's menu choice
    int MAX_LEVEL = 4; // Maximum achievable level for Math/PE
    int MAX_BP = 5; // Maximum bonding points
    int c, invalidExtra; // Variables to handle invalid extra input characters
    int result; // Stores the result of bonding attempt
    int exitLoop = 0;  // Controls when the menu loop ends
	morningDialog(day); // Display the morning dialogue for the day
    do {
        exitLoop = 0; // Reset exitLoop at the start of each iteration

        system("cls");
        printf("Day #%-63dDays Till Next Outing: %d\n", day, *daysTillOuting); // Display choices
        printf("Morning                                                             Next Outing Venue: %s\n", getOutingVenue(nextOuting));
        printf("Venue: Eden Academy                                                 AP Remaining: %d\n", *ap);
        printf("[1] Bond with Damian                                                [A] Info for Damian\n");
        printf("[2] Bond with Becky                                                 [B] Info for Becky\n");
        printf("[3] Bond with Mr. Henderson                                         [C] Info for Mr. Henderson\n");
        printf("[4] Go Home                                                         [S] Stats\n");

        printf("Your Choice: ");// Prompt user for input

        // Check for valid character input
        if (scanf(" %c", &choice) != 1) {
            while ((c = getchar()) != '\n');
            printf("\nInvalid input! Press Enter to try again...\n");
            getchar();
            exitLoop = 0; // Keep the loop running
        } else {
            invalidExtra = 0;
            while ((c = getchar()) != '\n') invalidExtra = 1; // Check for extra invalid characters

            if (invalidExtra == 1) { // Handle extra characters
                printf("\nInvalid input! Press Enter to try again...\n");
                getchar();
                exitLoop = 0;
            } else if (*ap == 0 && choice != '4' && choice != 'S' && choice != 's') { // AP check
                printf("\nNot enough AP! You must choose GO HOME.\nPress Enter...\n");
                getchar();
                exitLoop = 0;
            }
            // Bond with Damian
            else if (choice == '1') {
                int oldBP = *bpDamian; // Store old BP for comparison
                int damianChance;
                
                // Set bonding chance based on PE Level
                if (*peLvl == 1) {
                    damianChance = 0;
                } else if (*peLvl == 2) {
                    damianChance = 25;
                } else if (*peLvl == 3) {
                    damianChance = 50;
                } else {
                    damianChance = 75;
                }

                result = attemptBond(bpDamian, MAX_BP, ap, damianChance);// Attempt bonding

                // Display result messages
                if (result == 1 && *bpDamian > oldBP)
                    printf("\nDamian's BP increased to %d!\n\nPress to proceed to go home...\n", *bpDamian);
                else if (result == 0)
                    printf("\nNo change in Damian's BP. \n\nPress to proceed to go home...\n");
                else if (result == 2)
                    printf("\nLucky! AP increased. +2 AP\n\nPress to proceed to go home...\n");
                else if (result == 3)
                    printf("\nUnlucky! AP decreased. \n\nPress to proceed to go home...\n");

                getchar();
                exitLoop = 1; // End morning after bonding
            }
            else if (choice == '2') {
                int oldBP = *bpBecky; // Store old BP for comparison
                int beckyChance = 75; // Becky always 75% chance

                result = attemptBond(bpBecky, MAX_BP, ap, beckyChance);// Attempt bonding
                
				// Display result messages
                if (result == 1 && *bpBecky > oldBP)
                    printf("\nBecky's BP increased to %d!\n\nPress to proceed to go home...\n", *bpBecky);
                else if (result == 0)
                    printf("\nNo change in Becky's BP\n\nPress to proceed to go home...\n\n");
                else if (result == 2)
                    printf("\nLucky! AP increased. +2 AP\n\nPress to proceed to go home...\n\n");
                else if (result == 3)
                    printf("\nUnlucky! AP decreased. \n\nPress to proceed to go home...\n\n");

                getchar();
                exitLoop = 1;  // End morning after bonding
            }
            else if (choice == '3') {
                int oldBP = *bpHenderson; // Store old BP for comparison
                int hendersonChance;
                
                 // Set bonding chance based on Math Level
                if (*mathLvl == 1) {
                    hendersonChance = 0;
                } else if (*mathLvl == 2) {
                    hendersonChance = 50;
                } else if (*mathLvl == 3) {
                    hendersonChance = 75;
                } else {
                    hendersonChance = 100;
                }

                result = attemptBond(bpHenderson, MAX_BP, ap, hendersonChance);// Attempt bonding
                
				// Display result messages
                if (result == 1 && *bpHenderson > oldBP)
                    printf("\nMr. Henderson's BP increased to %d!\n\nPress to proceed to go home...\n", *bpHenderson);
                else if (result == 0)
                    printf("\nNo change in Mr. Henderson's BP.\n\nPress to proceed to go home...\n");
                else if (result == 2)
                    printf("\nLucky! AP increased. +2 AP\n\nPress to proceed to go home...\n");
                else if (result == 3)
                    printf("\nUnlucky! AP decreased. \n\nPress to proceed to go home...\n");

                getchar();
                exitLoop = 1; // End morning after bonding
            }
            else if (choice == 'A' || choice == 'a') { // Info for Damian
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
            else if (choice == 'B' || choice == 'b') { // Info for Becky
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
            else if (choice == 'C' || choice == 'c') { // Info for Henderson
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
            else if (choice == '4') { // Go Home
                printf("\nGoing home...\nPress Enter...\n");
                getchar();
                exitLoop = 1;
            }
            else if (choice == 'S' || choice == 's') { // Show Stats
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
            
            else { // Invalid choice
                printf("\nInvalid choice! Press Enter...\n");
                getchar();
                exitLoop = 0;
            }
        }
    } while (exitLoop == 0); // Repeat until a valid action ends the morning

// Afternoon narrative dialogue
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
    
	// Proceed to afternoon part of the day
    dayAfternoon(day, daysTillOuting, nextOuting, mathLvl, peLvl, mathExp, peExp, bpBond, bpDamian, bpBecky, bpHenderson, ap, bestAnglePark, bestAngleMall, bestAngleBeach, bestAngleAquarium, bestAngleMuseum, bestAngleAmusement, bestAngleDogland, magicNumberPark, magicNumberMall, magicNumberBeach, magicNumberAquarium, magicNumberMuseum, magicNumberAmusement, magicNumberDogland, outingsAttended);
}

/* 
showStats
Description: Displays the player's overall status including stats, bond levels, AP, and photo progress.
This function clears the screen, prints the current game day, number of outings attended, 
Math and PE levels, bond points, Action Points,and calculates the progress of memorable photos 
at each venue based on the difference between the magic number and the best angle achieved.
Precondition:
All integer parameters are initialized and valid.
MAX_LEVEL and MAX_BP reflect the game's maximum levels for stats and bonding.
Best angle values should be -1 if no photo has been taken yet.
Magic numbers should reflect the target photo angle for each venue.
@param mathLvl Player's current Math Level.
@param peLvl Player's current PE Level.
@param mathExp Player's accumulated Math EXP.
@param peExp Player's accumulated PE EXP.
@param bpDamian Damian Desmond Bond Points.
@param bpBecky Becky Blackbell Bond Points.
@param bpHenderson Mr. Henderson Bond Points.
@param bpBond Bond Forger Bond Points.
@param ap Player's current Action Points.
@param MAX_LEVEL Maximum level for Math/PE.
@param MAX_BP Maximum Bond Points.
@param bestAnglePark Best angle achieved at Park, -1 if none.
@param bestAngleMall Best angle achieved at City Mall, -1 if none.
@param bestAngleBeach Best angle achieved at Ostania Beach, -1 if none.
@param bestAngleAquarium Best angle achieved at West Berlint Aquarium, -1 if none.
@param bestAngleMuseum Best angle achieved at Ostania Art Museum, -1 if none.
@param bestAngleAmusement Best angle achieved at Berlint Mouseney Land, -1 if none.
@param bestAngleDogland Best angle achieved at Park Avenue Dogland, -1 if none.
@param daysElapsed Total number of days elapsed in the game.
@param outingsAttended Total number of outings attended.
@param magicNumberPark Magic number for Park photo minigame.
@param magicNumberMall Magic number for City Mall photo minigame.
@param magicNumberBeach Magic number for Ostania Beach photo minigame.
@param magicNumberAquarium Magic number for West Berlint Aquarium photo minigame.
@param magicNumberMuseum Magic number for Ostania Art Museum photo minigame.
@param magicNumberAmusement Magic number for Berlint Mouseney Land photo minigame.
@param magicNumberDogland Magic number for Park Avenue Dogland photo minigame.
@return None.
*/
void showStats(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int ap, int MAX_LEVEL, int MAX_BP, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int daysElapsed, int outingsAttended, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland) {
    system("cls");
    printf("OVERALL STATUS\n");
    printf("Days Elapsed: %d\n", daysElapsed);
    printf("Outings Attended: %d\n", outingsAttended);
    printf("Math Level: %d\n", mathLvl);
    printf("PE Level: %d\n", peLvl);
    printf("\nBond Level with Damian Desmond: ");
    if (bpDamian < 0) printf("N/A\n"); // No bonding attempted
    else if (bpDamian >= MAX_BP) printf("MAX\n"); // Maximum BP reached
    else printf("%d\n", bpDamian); // Current BP

    printf("Bond Level with Becky Blackbell: ");
    
    if (bpBecky < 0) printf("N/A\n"); // No bonding attempted
    else if (bpBecky >= MAX_BP) printf("MAX\n"); // Maximum BP reached
    else printf("%d\n", bpBecky); // Current BP

    printf("Bond Level with Mr. Henderson: ");
    if (bpHenderson < 0) printf("N/A\n"); // No bonding attempted
    else if (bpHenderson >= MAX_BP) printf("MAX\n"); // Maximum BP reached
    else printf("%d\n", bpHenderson); // Current BP

    printf("Bond Level with Bond Forger: ");
    if (bpBond < 0) printf("N/A\n"); // No bonding attempted
    else if (bpBond >= MAX_BP) printf("MAX\n"); // Maximum BP reached
    else printf("%d\n", bpBond); // Current BP

    printf("\nAP: %d\n", ap); // Display current Action Points
    
// Calculate closest photo differences for rating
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

    // Display Memorable Photo Levels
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

/*
gameEnding
Description: Determines and displays the ending of the game based on Anya's performance in math, PE, and photo challenges.
Precondition: All input variables must be properly initialized and reflect the player's current game state.
@param mathLvl The current level of Anya in Math.
@param peLvl The current level of Anya in PE.
@param mathExp The accumulated experience points in Math.
@param peExp The accumulated experience points in PE.
@param bpDamian Bond points with Damian.
@param bpBecky Bond points with Becky.
@param bpHenderson Bond points with Mr. Henderson.
@param bpBond Bond points with Bond.
@param MAX_LEVEL Maximum attainable level in any subject.
@param MAX_BP Maximum attainable bond points.
@param bestAnglePark Best angle achieved at Park minigame (-1 if not played).
@param bestAngleMall Best angle achieved at Mall minigame (-1 if not played).
@param bestAngleBeach Best angle achieved at Beach minigame (-1 if not played).
@param bestAngleAquarium Best angle achieved at Aquarium minigame (-1 if not played).
@param bestAngleMuseum Best angle achieved at Museum minigame (-1 if not played).
@param bestAngleAmusement Best angle achieved at Amusement minigame (-1 if not played).
@param bestAngleDogland Best angle achieved at Dogland minigame (-1 if not played).
@param magicNumberPark The target magic number for the Park minigame.
@param magicNumberMall The target magic number for the Mall minigame.
@param magicNumberBeach The target magic number for the Beach minigame.
@param magicNumberAquarium The target magic number for the Aquarium minigame.
@param magicNumberMuseum The target magic number for the Museum minigame.
@param magicNumberAmusement The target magic number for the Amusement minigame.
@param magicNumberDogland The target magic number for the Dogland minigame.
@return None.
*/
void gameEnding(int mathLvl, int peLvl, int mathExp, int peExp, int bpDamian, int bpBecky, int bpHenderson, int bpBond, int MAX_LEVEL, int MAX_BP, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland) {
  
int perfectCount = 0; // Counts the number of perfect minigame results

// Calculate differences between player's best angles and target magic numbers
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
     // Count perfect shots (exact match with magic numbers)
    if (closestDiffPark == 0) perfectCount++;
    if (closestDiffMall == 0) perfectCount++;
    if (closestDiffBeach == 0) perfectCount++;
    if (closestDiffAquarium == 0) perfectCount++;
    if (closestDiffMuseum == 0) perfectCount++;
    if (closestDiffAmusement == 0) perfectCount++;
    if (closestDiffDogland == 0) perfectCount++;

    system("cls");
    printf("FINAL RESULTS\n\n");
    // Determine which ending to display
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

/*
getOutingVenue
Description: Returns the name of the outing venue based on the numeric code provided.
Precondition: nextOuting must be a valid integer code representing an outing (1–7). 
@param nextOuting The code corresponding to a specific outing location.
@return A pointer to a string representing the name of the outing venue.
*/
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
    return venue; //returns the venue chosen
}

/*
memorablephoto
Description: Handles the photo minigame during an outing, allowing Anya to attempt capturing the perfect photo by guessing camera angles.
Precondition: 
day must be a valid day number in the game.
ap points must be valid (>=0).
venue must be a valid string representing the outing location.
magicNumber should be initialized (0 if not yet generated).
bestAngle should be -1 if no previous photo attempt exists.
@param day The current day number in the game.
@param ap Pointer to Anya’s available Action Points (AP); decremented if photo attempt occurs.
@param venue The name of the outing venue.
@param magicNumber Pointer to the target number for the photo minigame.
@param bestAngle Pointer to store the best angle achieved so far; updated if a new closest guess is made.
@return None.
*/
void memorablephoto(int day, int *ap, char *venue, int *magicNumber, int *bestAngle) {

    int skipPhotoProcess = 0;  // Flag to skip minigame if perfect photo was already taken

    int rolls = 5; // Number of attempts allowed
    int guess, lastGuess = -1; // Stores current and previous guesses
    int closestGuess; // Stores the guess closest to magicNumber
    int closestDiff = 1000; // Difference between guess and magicNumber
    int perfectShot = 0; // Flag for perfect photo

    // Initialize closestGuess based on previous bestAngle
    if (*bestAngle == -1) {
        closestGuess = 0;
    } else {
        closestGuess = *bestAngle;
    }

    // Check if a perfect shot was already achieved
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
    
    // Generate a new magic number if none exists yet
    if (*magicNumber == 0) {
        *magicNumber = rand() % 1000 + 1;
    }

    if (!skipPhotoProcess) {// Main guessing loop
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
                    perfectShot = 1;// Perfect photo achieved
                }
            }
        }
    }

    if (!skipPhotoProcess) { // Update bestAngle if a new closest guess was made
        *bestAngle = closestGuess;
    }
	// Show the result of the minigame
    system("cls");
    printf("Loid: Did you get the photos you needed?\n");
    printf("Yor: Amazing photos!\n");
    printf("Bond: *Borf!*\n");
    printf("Photo Rating: %s\n", getPhotoRating(closestDiff));
    printf("Closest Angle: %d\n", closestGuess);

    printf("\nPress Enter to Continue...");
    getchar();getchar();
}

/*
attemptBond
Description: Attempts to increase bond points (BP) with a character, consuming Action Points (AP) and applying random chance mechanics.
Precondition: 
bp must point to a valid integer representing current bond points.
ap must point to a valid integer representing current Action Points.
maxBP must be the maximum bond points attainable for the character.
chancePercent must be a value between 0 and 100 representing success probability.
@param bp Pointer to the current bond points of the character.
@param maxBP The maximum bond points possible with the character.
@param ap Pointer to Anya’s current Action Points; may be incremented or decremented based on the attempt.
@param chancePercent Percentage chance of successfully increasing bond points.
@return An integer representing the outcome of the attempt:
        1 = BP successfully increased.
        0 = Attempt failed, AP consumed.
        2 = Max BP reached, free AP gained.
        3 = Max BP reached, AP consumed.
       -1 = BP is below max but no attempt occurred.
*/
int attemptBond(int *bp, int maxBP, int *ap, int chancePercent) {
    int roll = rand() % 100; // Random number 0–99
    int result = -1;

    if (*bp < maxBP) {
        (*ap)--; // Consume 1 AP

        if (roll < chancePercent) { // Successful bond attempt
            (*bp)++;
            if (*bp == maxBP) { // Bonus AP for reaching max BP
                *ap += 3;
            }
            result = 1;
        } else {
            result = 0; // Failed attempt
        }
    } else { // Already at max BP
        int freeRoll = rand() % 100;
        if (freeRoll < 50) { // Chance to gain AP instead
            *ap += 2;
            result = 2;
        } else { // AP consumed despite max BP
            (*ap)--;
            result = 3;
        }
    }
    return result;
}

/*
dayAfternoon
Description: Handles the Afternoon phase of a game day, allowing the player to choose activities (study Math, train PE, bond, slack off) or view instructions/stats.
Precondition: 
All pointers must point to valid integers representing AP, skill levels, EXP, or bond points.
day and nextOuting must be valid integers.
bestAngle and magicNumber values must correspond to minigame progress.
@param day The current day number.
@param daysTillOuting Pointer to the remaining days until the next outing.
@param nextOuting Integer code for the next outing venue.
@param mathLvl Pointer to Anya's Math level.
@param peLvl Pointer to Anya's PE level.
@param mathExp Pointer to Anya's Math experience points.
@param peExp Pointer to Anya's PE experience points.
@param bpBond Pointer to Anya's bond points with Bond.
@param bpDamian Pointer to Anya's bond points with Damian.
@param bpBecky Pointer to Anya's bond points with Becky.
@param bpHenderson Pointer to Anya's bond points with Mr. Henderson.
@param ap Pointer to Anya's available Action Points.
@param bestAnglePark Best angle for Park photo minigame.
@param bestAngleMall Best angle for Mall photo minigame.
@param bestAngleBeach Best angle for Beach photo minigame.
@param bestAngleAquarium Best angle for Aquarium photo minigame.
@param bestAngleMuseum Best angle for Museum photo minigame.
@param bestAngleAmusement Best angle for Amusement photo minigame.
@param bestAngleDogland Best angle for Dogland photo minigame.
@param magicNumberPark Magic number target for Park photo minigame.
@param magicNumberMall Magic number target for Mall photo minigame.
@param magicNumberBeach Magic number target for Beach photo minigame.
@param magicNumberAquarium Magic number target for Aquarium photo minigame.
@param magicNumberMuseum Magic number target for Museum photo minigame.
@param magicNumberAmusement Magic number target for Amusement photo minigame.
@param magicNumberDogland Magic number target for Dogland photo minigame.
@param outingsAttended Total number of outings attended so far.
@return None.
*/
void dayAfternoon(int day, int *daysTillOuting, int nextOuting, int *mathLvl, int *peLvl, int *mathExp, int *peExp, int *bpBond, int *bpDamian, int *bpBecky, int *bpHenderson, int *ap, int bestAnglePark, int bestAngleMall, int bestAngleBeach, int bestAngleAquarium, int bestAngleMuseum, int bestAngleAmusement, int bestAngleDogland, int magicNumberPark, int magicNumberMall, int magicNumberBeach, int magicNumberAquarium, int magicNumberMuseum, int magicNumberAmusement, int magicNumberDogland, int outingsAttended) {

    char choice = '0';
    int MAX_LEVEL = 4; // Maximum skill level
    int MAX_BP = 5; // Maximum bond points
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

        printf("Your Choice: ");

        // Input validation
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
        // Show instructions for Math minigame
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
        
        // Show instructions for PE minigame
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
        
		// Show instructions for Bond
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
		// Launch Math minigame
        else if (choice == '1') {
            if (*ap > 0) {
                printf("\nLaunching Math Minigame...\nPress Enter...\n"); getchar();
                studyMinigame(mathLvl, mathExp, ap, day, *daysTillOuting, getOutingVenue(nextOuting));
                done = 1;
            } else {
                printf("\nNot enough AP!\nPress Enter...\n"); getchar();
            }
        }
		// Launch PE minigame
        else if (choice == '2') {
            if (*ap > 0) {
                printf("\nLaunching PE Minigame...\nPress Enter...\n"); getchar();
                peMinigame(peLvl, peExp, ap, day, *daysTillOuting, getOutingVenue(nextOuting));
                done = 1;
            } else {
                printf("\nNot enough AP!\nPress Enter...\n"); getchar();
            }
        }
		// Bond with Bond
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
        // Slack Off
        else if (choice == '4') {
            printf("\nSlack Off : Sleeping...\nYou regain 1 AP tomorrow.\nPress Enter...\n"); getchar();
            done = 1;
        }
        // Show Stats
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
        // Invalid choice        	
        else {
            printf("\nInvalid choice! Press Enter...\n"); getchar();
        }
    }
}

/*
morningDialog
Description: Displays the morning dialogue sequence showing interactions between Anya and other characters.
Precondition: The parameter 'day' is a positive integer representing the current day in the game.
@param day The current day number to display in the dialogue.
@return None.
*/
void morningDialog(int day){
	system("cls"); // Clear the console screen
    printf("Day #%d\n", day); // Display the current day
    printf("Venue: Eden Academy\n\n"); // Display location
	    // Dialogue sequence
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

/*
getPhotoRating
Description: Returns a textual rating based on how close the guessed photo angle is to the magic number.
Precondition: closestDiff represents the absolute difference between the guessed angle and the magic number should be >= -1.
@param closestDiff The absolute difference between the guessed angle and the target magic number.
@return A pointer to a string representing the photo rating:
        "PERFECT (Complete)" if exact match,
        "VERY GOOD" if difference <= 10,
        "OKAY" if difference <= 100,
        "NOT GOOD" otherwise.
        "N/A" if negative.
*/
char *getPhotoRating(int closestDiff) {
    char *rating; // Hold the string representing the rating

    if (closestDiff < 0) { // If difference is negative (invalid), assign lowest rating
        rating = "N/A"; 
    } else if (closestDiff == 0) { // If difference is exactly 0 (perfect match)
        rating = "PERFECT (Complete)"; 
    } else if (closestDiff <= 10) {  // If difference is small (1–10)
        rating = "VERY GOOD";
    } else if (closestDiff <= 100) {  // If difference is moderate (11–100)
        rating = "OKAY";
    } else {
        rating = "NOT GOOD"; // If difference is large (>100)

    }

    return rating; // Return the string pointer representing the rating
}

/*
timedInput
Description: Reads an integer input from the user with a time limit, allowing negative numbers, and returns INT_MIN if the time expires.
Precondition: TIME_LIMIT is a positive integer representing seconds and user input must be numeric or a leading '-' for negative numbers.
@param TIME_LIMIT The maximum number of seconds the user has to input a number.
@return The integer entered by the user, or INT_MIN if the user fails to provide input within the time limit.
*/
int timedInput(int TIME_LIMIT) {
    int number = 0; // Stores the numeric input as it is typed
    int sign = 1; // Tracks if the number is negative
    int inputStarted = 0; // Flag to check if user has started typing a number
    int finished = 0; // Flag to indicate if input is complete
    int result = INT_MIN; // Default return value if user fails to input in time
    time_t startTime = time(NULL); // Record start time to enforce time limit

    printf("Answer (You have %d seconds): ", TIME_LIMIT); // Prompt user with time limit

    while ((int)(time(NULL) - startTime) < TIME_LIMIT && !finished) {// Loop until time limit is reached or user finishes input
        if (_kbhit()){ // Check if a key has been pressed
            char ch = _getch(); // Read the pressed key without waiting for Enter

            if (ch >= '0' && ch <= '9') { // If key is a digit
                number = number * 10 + (ch - '0'); // Build the number digit by digit
                putchar(ch); // Display the digit
                inputStarted = 1; // Mark that input has started
            } 
            else if (ch == '-' && !inputStarted) { // Allow negative sign only at start
                sign = -1; // Mark number as negative
                putchar(ch); // Display the minus sign
            } 
            else if (ch == '\r') {  // If Enter is pressed
                result = number * sign; // Finalize the result
                finished = 1; // Mark input as finished
            }
        }
    }

    if (!finished) {    // If user did not finish input in time
        printf("\nTime's up! Question skipped.\nPress Enter to continue...");
        getchar(); // Wait for user to press Enter
        result = INT_MIN; // Return default "skipped" value
    }

    return result; // Return the input or INT_MIN if skipped
}

/*
studyMinigame
Description: Launches the Math minigame where Anya answers arithmetic questions to gain EXP and potentially level up.
Precondition: 
mathLvl and mathExp point to valid integers representing Anya's Math level and EXP.
ap points to valid integer representing available Action Points.
day, daysTillNextOuting are valid integers.
nextOutingVenue points to a valid string representing the next outing location.
@param mathLvl Pointer to Anya's Math level.
@param mathExp Pointer to Anya's Math experience points.
@param ap Pointer to Anya's available Action Points.
@param day Current day number.
@param daysTillNextOuting Number of days remaining until next outing.
@param nextOutingVenue String representing the next outing venue.
@return None.
*/
void studyMinigame(int *mathLvl, int *mathExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue) {
    int canStudy = 1; // Flag to check if Anya can study (enough AP)
    int lucky = 0; // Flag if lucky AP recovery occurs
    int perfect = 0; // Flag for perfect score at max level
    const int TIME_LIMIT = 20; // const int is used to make TIME_LIMIT a fixed, read-only value that cannot be 
						   	   // changed during the function. This is the time limit per question

    if (*ap <= 0) {
        printf("\nNot enough AP to study Math!\nPress Enter...\n");
        getchar();
        canStudy = 0;  // Skip the minigame if no AP
    }

    if (canStudy) { // Only start minigame if Anya can study
        (*ap)--; // Deduct 1 AP for starting minigame

        int correct = 0; // Count of correct answers
        int i, total, a, b, ans; // Loop counter, total questions, operands, answer
        char op; // Operator (+, -, *)

        // Determine number of questions based on Math level
        if (*mathLvl == 1) {
            total = 5; // Level 1 has 5 questions
        } else {
            total = 10; // Level 2 and above have 10 questions
        }

        for (i = 0; i < total; i++) { // Loop through all questions
            // Generate question based on Math level
            if (*mathLvl == 1) { // Level 1: Addition/Subtraction 1–999
                a = rand() % 999 + 1;
                b = rand() % 999 + 1;
                if (rand() % 2 == 0) {
                    op = '+';
                } else {
                    op = '-';
                }
            } else if (*mathLvl == 2) { // Level 2: Add/Sub 1–9999 or Multiply 1–20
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
            } else { // Level 3 and MAX: Add/Sub 1–9999 or Multiply 1–50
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

            int validInput = 0; // Flag to validate user input
            ans = INT_MIN; // Default value if timeout occurs

            while (!validInput) { // Input loop
                system("cls");
                printf("Minigame: Studying with Loid!\n");
                printf("Question #%d of %d\n", i + 1, total);
                printf("Loid: What is %d %c %d?\n", a, op, b);

                ans = timedInput(TIME_LIMIT); // Get input with timeout
                validInput = 1;  // Exit loop regardless of input
            }
            
            // Calculate correct answer
            int correctAns;
            if (op == '+') {
                correctAns = a + b;
            } else if (op == '-') {
                correctAns = a - b;
            } else {
                correctAns = a * b;
            }

            if (ans == correctAns) correct++; // Increment correct counter if answer matches
        }

        // Calculate score percentage
        double scorePercent = (double)correct / total;
        int expGained = 0; // Experience gained in this session

        if (*mathLvl < 4) { // If not max level
            if (scorePercent == 1.0) {
                expGained = 3;
            } else if (scorePercent >= 0.8) {
                expGained = 2;
            } else if (scorePercent >= 0.6) {
                expGained = 1;
            }

            *mathExp += expGained; // Add EXP

            int expToLevel; // EXP needed to level up
            if (*mathLvl == 1) {
                expToLevel = 5;
            } else if (*mathLvl == 2) {
                expToLevel = 10;
            } else {
                expToLevel = 15;
            }

            if (*mathExp >= expToLevel) { // Level up if enough EXP
                *mathLvl += 1;
                *mathExp = 0;
                printf("Math Level Up!\n");
            }

            if (scorePercent == 1.0 && rand() % 100 < 50) { // 50% chance to gain extra AP
                (*ap)++;
                lucky = 1;
            }
        } else { // MAX level behavior
            if (scorePercent == 1.0) {
                (*ap) += 2; // Perfect score adds 2 AP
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

/*
peMinigame
Description: Runs the Physical Education (PE) minigame where Anya must perform prompts from Yor
to gain EXP, level up PE skills, and possibly earn bonus AP.
Precondition: 
The pointers to peLvl, peExp, and ap must point to valid integers. 
The day, daysTillNextOuting, and nextOutingVenue must be valid for display purposes.
@param peLvl Pointer to Anya's current PE level, may increase during the minigame.
@param peExp Pointer to Anya's current PE experience points, updated based on performance.
@param ap Pointer to Anya's current Action Points, deducted for playing and possibly increased as bonus.
@param day The current in-game day number, used for display purposes.
@param daysTillNextOuting Number of days until the next outing, displayed during the minigame.
@param nextOutingVenue String representing the next outing venue, displayed during the minigame.
@return None.
*/
void peMinigame(int *peLvl, int *peExp, int *ap, int day, int daysTillNextOuting, char *nextOutingVenue){
    int total = 10; // Total number of moves/prompts in this PE minigame
    int correct = 0; // Counter for the number of correct moves
    int promptCode, i; // promptCode stores the current move, i is loop counter
    char input; // Stores player input
    int expGained = 0; // Tracks experience gained from this session
    int bonusObtained = 0; // Tracks if bonus AP was gained
    int canTrain = 1; // Flag to check if player can participate
    const int TIME_LIMIT = 5; // const int is used to make TIME_LIMIT a fixed, read-only value that cannot be 
						   	   // changed during the function. This is the time limit per question

    if (*ap <= 0) { // Check if player has enough AP to start
        printf("\nNot enough AP to train PE!\nPress Enter...\n");
        getchar(); getchar();
        canTrain = 0; // Disable training if AP insufficient
    }

    if (canTrain) { // Only proceed if player can train
        (*ap)--; // Deduct 1 AP for starting the minigame

        for (i = 0; i < total; i++) { // Loop through each move
            if (*peLvl == 1) promptCode = rand() % 4 + 1; // Level 1: 4 possible moves
            else if (*peLvl == 2) promptCode = rand() % 8 + 1; // Level 2: 8 possible moves
            else promptCode = rand() % 16 + 1; // Level 3: 16 possible moves

            int validInput = 0; // Flag to validate input
            while (!validInput) { // Loop until a valid input is received
                system("cls");
                printf("Minigame: Train Physical Activity with Yor!\n");
                printf("Current PE Level: Level %d\n", *peLvl);
                printf("Move #%d of %d\n", i + 1, total);

                switch (promptCode) { // Display the instruction corresponding to the prompt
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

                time_t startTime = time(NULL); // Start timing
                int timeElapsed = 0;
                input = 0;
                int timedOut = 0;

                while (!input && timeElapsed < TIME_LIMIT) { // Loop until input or timeout
                    if (kbhit()) { // If a key is pressed
                        input = getchar();
                        while (getchar() != '\n');
                    }
                    timeElapsed = (int)(time(NULL) - startTime); // Update elapsed time
                    if (!input && timeElapsed >= TIME_LIMIT) timedOut = 1; // Check timeout
                }

                if (timedOut) { // If player ran out of time
                    printf("\nTime's up! Move skipped.\nPress Enter to continue...");
                    getchar();
                    validInput = 1; // Skip this move
                } else {
                    int isCorrect = 0; // Flag for correct input
                    int validKey = 1; // Flag for valid key press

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
                    // Level 2+ keypad inputs
                    if (*peLvl >= 2) {
                        if ((promptCode == 5 && input == '8') ||
                            (promptCode == 6 && input == '2') ||
                            (promptCode == 7 && input == '6') ||
                            (promptCode == 8 && input == '4')) {
                            isCorrect = 1;
                        }
                    }
                    // Level 3+ keypad inputs
                    if (*peLvl >= 3) {
                        if ((promptCode == 13 && input == '7') ||
                            (promptCode == 14 && input == '9') ||
                            (promptCode == 15 && input == '1') ||
                            (promptCode == 16 && input == '3')) {
                            isCorrect = 1;
                        }
                    }

                    // Validate key input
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
                        validInput = 1; // Accept input
                        if (isCorrect) correct++; // Increment correct counter
                    }
                }
            }
        }

        double percent = (double)correct / total; // Calculate accuracy percent

        if (*peLvl < 4) { // Levels below MAX
            if (percent == 1.0) expGained = 3;
            else if (percent >= 0.8) expGained = 2;
            else if (percent >= 0.6) expGained = 1;

            *peExp += expGained; // Add EXP

            int expReq; // Determine EXP required for next level
            if (*peLvl == 1) expReq = 5;
            else if (*peLvl == 2) expReq = 10;
            else expReq = 15;

            if (*peExp >= expReq && *peLvl < 4) {// Level up if enough EXP
                (*peLvl)++;
                *peExp = 0;
                printf("PE Level Up!\n");
            }

            if (percent == 1.0 && rand() % 100 < 50) {// Bonus AP chance
                (*ap)++;
                bonusObtained = 1;
            }
        }

        if (*peLvl == 4 && percent == 1.0 && rand() % 100 < 60) { // MAX level perfect bonus
            (*ap) += 2;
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

    int expReq; // Recalculate EXP required for display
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

