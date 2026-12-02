#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int CountSymbols(const char* ftxt)
{
    FILE* f = fopen(ftxt, "r");    // відкрили файл для зчитування
    if (f == NULL)
        return -1;                  // файл не вдалося відкрити

    int k = 0;                      // загальна кількість символів + - =
    int c;                          
    while ((c = fgetc(f)) != EOF)  
    {
        if (c == '+' || c == '-' || c == '=')
            k++;
    }

    fclose(f);                     
    return k;
}

int main()
{
    char ftxt[100];                // ім'я файлу t
    printf("enter file name: ");
    scanf("%99s", ftxt);

    int k = CountSymbols(ftxt);
    if (k < 0)
        printf("Error: cannot open file '%s'\n", ftxt);
    else
        printf("k(+, -, =) = %d\n", k);

    return 0;
}