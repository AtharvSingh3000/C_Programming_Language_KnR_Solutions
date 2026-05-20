#include <stdio.h>
#include <string.h>

#define MAXLINES 5
#define MAXLEN 100

int main()
{
    char lines[MAXLINES][MAXLEN];
    int i;

    for(i = 0; i < MAXLINES; i++)
    {
        fgets(lines[i], MAXLEN, stdin);
    }

    printf("\nStored Lines:\n");

    for(i = 0; i < MAXLINES; i++)
    {
        printf("%s", lines[i]);
    }

    return 0;
}
