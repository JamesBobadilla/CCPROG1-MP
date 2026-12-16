int generateRandomValue(int min,int max)
{
	int randNo;
	randNo = (rand() % (max - min + 1)) + min;
	return randNo;
}

void mathGame(int N) // N = determines the no. of questions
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
		/* opA and opB are values between 1 to 50 inclusively */
		opA = generateRandomValue(1,50);
		opB = generateRandomValue(1,50);
		
		/* mathOP is a value between 1 to 3 
			1 = addition
			2 = subtraction
			3 = multiplication
		*/
		mathOP = generateRandomValue(1,3);
		
		if (mathOP == 1) // addition
			nAnswer = opA + opB;
		else if (mathOP == 2) // subtraction
			nAnswer = opA - opB;
		else if (mathOP == 3) // multiplication
			nAnswer = opA * opB;
			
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
	printf ("Hope you enjoyed!");
}

int main()
{
	int N = QUESTIONS;
	
	srand(time(NULL));
	
	mathGame(QUESTIONS);
	
	return 0;
}
