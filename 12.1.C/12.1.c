#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void CreateBIN(const char* fname) /* створення файлу символів з введених рядків */
{
    FILE* f = fopen(fname, "wb");       /* відкрили файл для запису */
    if (f == NULL)
    {
        printf("Error: cannot open file '%s'\n", fname);
        return;
    }

    char ch;                            /* відповідь користувача – чи продовжувати введення */
    char s[256];                        /* введений користувачем рядок */
    int c;
    int i;

    /* після введення імені файлу в буфері лишився символ нового рядка */
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    do
    {
        printf("enter line: ");
        if (fgets(s, (int)sizeof(s), stdin) == NULL) /* ввели рядок */
            break;
        for (i = 0; s[i] != '\0' && s[i] != '\n' && s[i] != '\r'; i++) /* скануємо рядок */
            fwrite(&s[i], sizeof(s[i]), 1, f); /* записали символ у файл */
        printf("continue? (y/n): ");
        if (scanf(" %c", &ch) != 1)
            break;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    } while (ch == 'y' || ch == 'Y');

    printf("\n");
    fclose(f);
}

void PrintBIN(const char* fname) /* виведення файлу на екран */
{
    FILE* f = fopen(fname, "rb");       /* відкрили файл для зчитування */
    if (f == NULL)
    {
        printf("Error: cannot open file '%s'\n", fname);
        return;
    }

    char c;                             /* прочитаний символ */
    while (fread(&c, sizeof(c), 1, f) == 1) /* поки можна прочитати символ */
        printf("%c\n", c);              /* виводимо його на екран */
    printf("\n");
    fclose(f);
}

void ProcessBIN1(const char* fname, const char* gname) /* переписати із файлу f */
{                                                       /* у файл g символи, які не є цифрами */
    FILE* f = fopen(fname, "rb");       /* відкрили файл для зчитування */
    if (f == NULL)
    {
        printf("Error: cannot open file '%s'\n", fname);
        return;
    }
    FILE* g = fopen(gname, "wb");       /* відкрили файл для запису */
    if (g == NULL)
    {
        printf("Error: cannot open file '%s'\n", gname);
        fclose(f);
        return;
    }

    char c;                             /* прочитаний символ */
    while (fread(&c, sizeof(c), 1, f) == 1) /* поки можна прочитати символ */
    {
        if (c < '0' || c > '9')         /* якщо символ не є зображенням цифри */
            fwrite(&c, sizeof(c), 1, g); /* записуємо його у файл g */
    }

    fclose(f);
    fclose(g);
}
#ifndef UNIT_TEST
int main()
{
    char fname[100];                    /* ім'я першого файлу */
    printf("enter file name 1: ");
    scanf("%99s", fname);
    CreateBIN(fname);                   /* ввели рядки файлу з клавіатури */
    PrintBIN(fname);                    /* вивели вміст першого файлу на екран */

    char gname[100];                    /* ім'я другого файлу */
    printf("enter file name 2: ");
    scanf("%99s", gname);
    ProcessBIN1(fname, gname);          /* символи, які не є цифрами */
    PrintBIN(gname);                    /* вивели вміст результуючого файлу на екран */
    return 0;
}
#endif