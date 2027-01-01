#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 500

void ask(char msg[], char text[])
{
    do
    {
        printf("%s", msg);
        if (fgets(text, SIZE, stdin) == NULL)
        {
            exit(0);
        }
        if (strchr(text, '\n') == NULL)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        text[strcspn(text, "\n")] = '\0';
    } while (text[0] == '\0');
}

void printQuestion(FILE *out, int num, char question[], char option[][SIZE])
{
    int i;
    fprintf(out, "\n%d. %s\n", num, question);
    for (i = 0; i < 4; i++)
    {
        fprintf(out, "   %c) %s\n", 'A' + i, option[i]);
    }
}

int main()
{
    char title[SIZE], question[SIZE], option[4][SIZE], input[SIZE];
    char prompt[20];
    char correct;
    int count = 0, i;
    FILE *paper, *key;

    printf("========== QUIZ BUILDER ==========\n");
    ask("Paper title: ", title);

    paper = fopen("question_paper.txt", "a");
    key = fopen("answer_key.txt", "a");
    if (paper == NULL || key == NULL)
    {
        printf("Could not open the files.\n");
        return 1;
    }
    fprintf(paper, "\n===== %s =====\n", title);
    fprintf(key, "\n===== %s =====\n", title);

    while (1)
    {
        printf("\n--- Question %d ---\n", count + 1);
        ask("Question (0 to finish): ", question);
        if (strcmp(question, "0") == 0)
        {
            break;
        }

        for (i = 0; i < 4; i++)
        {
            sprintf(prompt, "Option %c: ", 'A' + i);
            ask(prompt, option[i]);
        }

        do
        {
            ask("Correct option (A-D): ", input);
        } while (strchr("ABCDabcd", input[0]) == NULL || input[1] != '\0');

        correct = input[0];
        if (correct >= 'a')
        {
            correct = correct - 'a' + 'A';
        }

        printQuestion(stdout, count + 1, question, option);
        printf("   Answer: %c\n", correct);

        do
        {
            ask("Save this question? (y/n): ", input);
        } while (strchr("yYnN", input[0]) == NULL);

        if (input[0] == 'n' || input[0] == 'N')
        {
            printf("Not saved. Enter it again.\n");
            continue;
        }

        count++;
        printQuestion(paper, count, question, option);
        fprintf(key, "%d. %c\n", count, correct);
        fflush(paper);
        fflush(key);
    }

    fclose(paper);
    fclose(key);
    printf("\n%d question(s) saved.\n", count);
    printf("Paper: question_paper.txt\nAnswers: answer_key.txt\n");

    return 0;
}
