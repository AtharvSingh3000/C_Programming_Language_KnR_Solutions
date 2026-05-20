#include <stdio.h>
#include <string.h>

#define MAXLINES 100
#define MAXLEN 100

int main()
{
    char lines[MAXLINES][MAXLEN];
    int count = 0;
    int n = 3;

    while(fgets(lines[count], MAXLEN, stdin) != NULL)
    {
        count++;
    }

    printf("\nLast %d lines:\n", n);

    for(int i = count - n; i < count; i++)
    {
        if(i >= 0)
            printf("%s", lines[i]);
    }

    return 0;
}
