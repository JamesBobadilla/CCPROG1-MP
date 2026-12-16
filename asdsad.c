void studyMinigame(int *mathLvl, int *mathExp, int *ap) {
    int correct = 0, total = (*mathLvl == 1 ? 5 : 10);
    for (int i = 0; i < total; i++) {
        int a = rand() % 999 + 1;
        int b = rand() % 999 + 1;
        int ans;
        printf("Loid: What is %d + %d? ", a, b);
        scanf("%d", &ans);
        if (ans == a + b) correct++;
    }
    if (correct >= total * 0.8) (*mathExp) += 2;
    else if (correct >= total * 0.6) (*mathExp)++;

    if ((*mathLvl == 1 && *mathExp >= 5) || (*mathLvl == 2 && *mathExp >= 10)) {
        (*mathLvl)++; *mathExp = 0;
        printf("Math Level Up!\n");
    }
    (*ap)--;
}


