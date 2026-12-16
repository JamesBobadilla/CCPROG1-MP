#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LIVES 15

int generateRandomValue(int min,int max)
{
	int randNo;
	
	randNo = (rand() % (max - min + 1)) + min;
	
	return randNo;
}

void guessingGame(int *nMind)
{
	// Declare the following:
	// 1 = The value to be guessed
	// 2 = The input proper
	// 3 = A flag (bGuessed) to determine whether the user has "guessed" the value or not
	//		initially, the flag is set to false / 0
	
	
	/* Step 1: Initialize the random value that the user will guess */
	/* Step 2: Perform the loop construct accordingly 
				Continuously check if the user has guessed the value:
					if guess == value
						WIN
					else if guess < value
						say HIGHER
					else if guess > value
						say LOWER */
						
	int randomValue; // hidden value
	int bWon = 0; // boolean flag to determine if the user has won or not
	int nGuess; // user input
	int nLives = LIVES; // Determines the no. of guesses available
	
	randomValue = generateRandomValue (1,1000); // Between 1 to 1000
	
	system ("cls");
	printf ("Current mind level: %d\n",*nMind);
	printf ("A random number has been generated.\n ");
	
	while (!bWon && nLives > 0)
	{
		printf ("\n");
		printf ("LIVES Left: %d\n",nLives);
		printf ("Enter your guess: ");
		scanf ("%d",&nGuess);
		
		if (nGuess == randomValue) // WON!
			bWon = 1;
		else if (nGuess < randomValue)
		{
			printf ("Guess HIGHER!\n");
			nLives--;
		}
		else if (nGuess > randomValue)
		{
			printf ("Guess LOWER!\n");
			nLives--;
		}
 	}
 	
 	if (bWon)
 	{
	 	system ("cls");
 		printf ("CONGRATULATIONS! The number was %d\n",randomValue);
		printf ("Mind value increased by 2!\n");
		
		(*nMind) += 2;
		printf ("Mind value is now: %d\n",*nMind);
 	}
 	else
 	{
 		printf ("YOU RAN OUT OF LIVES! The number was %d\n",randomValue);
 		printf ("Mind value increased by 1!\n");
 		
 		(*nMind) += 1;
 		printf ("Mind value is now: %d\n",*nMind);
 	}
 	system ("pause");
}

void mathGame(int N,int *nMath) // N = determines the no. of questions
{
	int opA, opB;
	int mathOP;
	int nAnswer;
	int nInput;
	
	int i; // counter variable
	
	int nCorrect = 0;
	
	for (i = 0;i < N;i++) // N times
	{
		system("cls");
		printf ("Current Math Level: %d\n\n",*nMath);
		/* 
			MODIFIED Math Game: Generate the operator FIRST
			mathOP is a value between 1 to 3 
			1 = addition
			2 = subtraction
			3 = multiplication
		*/
		mathOP = generateRandomValue(1,3);
		
		/* MODIFIED Math Game: This is where you generate the operands */
		
		if (mathOP == 1) // addition
		{
			/* opA and opB are values between 1 to 999 inclusively */
			opA = generateRandomValue(1,999);
			opB = generateRandomValue(1,999);
		
			nAnswer = opA + opB;
		}
		else if (mathOP == 2) // subtraction
		{
			/* opA and opB are values between 1 to 999 inclusively */
			opA = generateRandomValue(1,999);
			opB = generateRandomValue(1,999);
		
			nAnswer = opA - opB;
		}
		else if (mathOP == 3) // multiplication
		{
			/* opA and opB are values between 1 to 99 inclusively */
			opA = generateRandomValue(1,99);
			opB = generateRandomValue(1,99);
			nAnswer = opA * opB;
		}
			
		/* Render the math question */
		printf ("Question #%d of %d\n",(i+1),N);
		printf ("No. of correct answers so far: %d\n",nCorrect);
		printf ("\n");
		printf ("ANSWER THIS!\n");
		printf ("\n");
		printf ("Question: ");
		printf ("%d ",opA);
		
		switch (mathOP)
		{
			case 1: // addition
				printf ("+ "); break;
			case 2: // subtraction
				printf ("- "); break;
			case 3: // multiplication
				printf ("* "); break;
		}
		printf ("%d = ??\n",opB);
		printf ("\n");
		printf ("Your answer: ");
		
		scanf ("%d",&nInput);
		
		if (nInput == nAnswer)
		{
			printf ("CORRECT!\n");
			nCorrect++;
		}
		else
			printf ("WRONG!\n");
		
		printf ("The correct answer is: %d\n\n",nAnswer);
		system ("pause");
	}
	
	system("cls");
	printf ("No of correct answers: %d out of %d\n",nCorrect,N);
	printf ("\n");
	if (nCorrect > 6)
	{
		printf ("MATH Level increased by 2!\n\n");
		(*nMath) += 2;
	}
	else
	{
		printf ("MATH level increased by 1!\n\n");
		(*nMath) += 1;
	}
	printf ("Hope you enjoyed!\n");
	
	system("pause");
}


void expMenu (int *nExp)
{
	int bQuit = 0;
	int nChoice;
	int nVal;
	
	do // Outer loop
	{
		do // Inner loop
		{
			system("cls");
			printf ("*****************************************************\n");
			printf ("*EXP Modifier!                                      *\n");
			printf ("*****************************************************\n");
			printf ("\n");
			printf ("Current EXP Value: %d\n",*nExp);
			printf ("\n");
			printf ("[1] Increase EXP Value by 1.\n");
			printf ("[2] Decrease EXP Value by 1.\n");
			printf ("[3] Increase or Decrease EXP Value by fixed amount.\n");
			printf ("[4] Return to main menu\n");
			printf ("\n");
			printf ("Your choice: ");
			scanf ("%d",&nChoice);
			// Valid input: nChoice >= 1 && nChoice <= 4
			// True condition for invalid inputs: !(nChoice >= 1 && nChoice <= 4)
		} while	(!(nChoice >= 1 && nChoice <= 4));
		
		
		/* UI operations */
		switch (nChoice)
		{
			case 1: // Increase EXP Value by 1:
				(*nExp)++;
				break;
				
			case 2: // Decrease EXP Value by 1:
				(*nExp)--;
				break;
				
			case 3: // Increase or decrease bond value by fixed amount:
				printf ("\n");
				printf ("Enter a value to increase the EXP value (negative decreases): ");
				scanf ("%d",&nVal);
				(*nExp) += nVal;
				break;
				
			case 4:
				bQuit = 1;
				break;
		}
		
		/* if else equivalent of the above switch statement:
		
			if (nChoice == 1)
				(*nExp)++;
			else if (nChoice == 2)
				(*nExp)--;
			else if (nChoice == 3)
			{
				printf ("\n");
				printf ("Enter a value o increase the Bond value (negative decreases): ");
				scanf ("%d",&nVal);
				(*nExp) += nVal;
			}
			else if (nChoice == 4)
				bQuit = 1;
		*/
	} while(!bQuit);
	
	// Note: Since this is NOT the main menu, quitting this UI will return to the previous
	// screen and NOT terminate the program
}

void bondMenu (int *nBond)
{
	int bQuit = 0;
	int nChoice;
	int nVal;
	
	do // Outer loop
	{
		do // Inner loop
		{
			system("cls");
			printf ("*****************************************************\n");
			printf ("*BOND Modifier!                                     *\n");
			printf ("*****************************************************\n");
			printf ("\n");
			printf ("Current Bond Value: %d\n",*nBond);
			printf ("\n");
			printf ("[1] Increase Bond Value by 1.\n");
			printf ("[2] Decrease Bond Value by 1.\n");
			printf ("[3] Increase or Decrease Bond Value by fixed amount.\n");
			printf ("[4] Return to main menu\n");
			printf ("\n");
			printf ("Your choice: ");
			scanf ("%d",&nChoice);
			// Valid input: nChoice >= 1 && nChoice <= 4
			// True condition for invalid inputs: !(nChoice >= 1 && nChoice <= 4)
		} while	(!(nChoice >= 1 && nChoice <= 4));
		
		
		/* UI operations */
		switch (nChoice)
		{
			case 1: // Increase Bond Value by 1:
				(*nBond)++;
				break;
				
			case 2: // Decrease Bond Value by 1:
				(*nBond)--;
				break;
				
			case 3: // Increase or decrease bond value by fixed amount:
				printf ("\n");
				printf ("Enter a value to increase the Bond value (negative decreases): ");
				scanf ("%d",&nVal);
				(*nBond) += nVal;
				break;
				
			case 4:
				bQuit = 1;
				break;
		}
		
		/* if else equivalent of the above switch statement:
		
			if (nChoice == 1)
				(*nBond)++;
			else if (nChoice == 2)
				(*nBond)--;
			else if (nChoice == 3)
			{
				printf ("\n");
				printf ("Enter a value o increase the Bond value (negative decreases): ");
				scanf ("%d",&nVal);
				(*nBond) += nVal;
			}
			else if (nChoice == 4)
				bQuit = 1;
		*/
	} while(!bQuit);
	
	// Note: Since this is NOT the main menu, quitting this UI will return to the previous
	// screen and NOT terminate the program
}

void mainMenu(int *nBond,int *nExp,int *nMind,int *nMath)
{
	/* In this example: The user will have:
		option [1] - Modify Bond level
		option [2] - Modify EXP level
		option [3] - "Quit"
	*/
	
	int bQuit = 0; // The boolean integer flag for the outer loop
	
	int nChoice; // Variable used for user input
	
	
	do // Outer Loop
	{
		do
		{
			system("cls"); // Clear the screen
			/* From here, you are free to design your user interface however you please */
			
			printf ("*****************************************************\n");
			printf ("*CCPROG1 sample value sharing between menus!        *\n");
			printf ("*****************************************************\n");
			printf ("\n");
			printf ("Current Bond Value: %d\n",*nBond); // Don't forget the * operator for pointers
			printf ("Current EXP value: %d\n",*nExp); // See above
			printf ("Current Mind Reading ability level: %d\n",*nMind);
			printf ("Current Math Proficiency level: %d\n",*nMath);
			printf ("\n");
			printf ("[1] - Modify Bond value\n");
			printf ("[2] - Modify EXP value\n");
			printf ("[3] - Play Guess the No. Game (Increases your Mind-reading stats)\n");
			printf ("[4] - Play Math Game (Increases your Math Level)\n");
			printf ("[5] - Quit\n");
			printf ("\n");
			printf ("Your choice: ");
			scanf ("%d",&nChoice);
			
			// Valid inputs: 1, 2, 3, 4, and 5
			// Valid input condition: nChoice >= 1 && nChoice <= 5
			// invalid input true condition: !(Valid input condition)
			//								: !(nChoice >= 1 && nChoice <= 5)
			//								: nChoice < 1 || nChoice > 5
		} while (!(nChoice >= 1 && nChoice <= 5)); // To derive the "invalid input true condition", determine the condition
					// where the input is valid. Afterwards, simply put a ! unary operator
					// before it
		
		/* UI operations / options through a switch or if else is now done here */
		
		if (nChoice == 1)
			bondMenu(nBond); // Modify Bond Value inside nBond
		else if (nChoice == 2)
			expMenu(nExp);// Modify EXP value inside nExp
		else if (nChoice == 3)
			guessingGame(nMind); // guess the no. game
		else if (nChoice == 4)
			mathGame(10,nMath); // math game
		else if (nChoice == 5)
			bQuit = 1;
		
			
	} while(!bQuit);
}

int main()
{
	/* Declare variables in this location */
	int nBond = 0, nExp = 0;
	
	/* NEW WITH THE MINI GAMES:
		nMind = Mind reading ability
		nMath = Math proficiency
	*/
	int nMind = 0, nMath = 0;
	
	srand(time(NULL));
	
	mainMenu(&nBond,&nExp,&nMind,&nMath);
	
	system("cls");
	printf ("\n");
	printf ("FINAL VALUES:\n");
	printf ("Bond: %d\n",nBond);
	printf ("nExp: %d\n",nExp);
	printf ("nMind (Mind reading level): %d\n",nMind);
	printf ("nMath (Math Proficency level): %d\n\n",nMath);
	printf ("End of the program. Hope you enjoyed!\n");
	system ("pause");
	return 0;
}
