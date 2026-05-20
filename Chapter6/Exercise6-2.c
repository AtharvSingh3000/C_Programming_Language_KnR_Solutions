#include <stdio.h>
#include <string.h>

#define MAXWORDS 100
#define MAXLEN 100

int main()
{
    char words[MAXWORDS][MAXLEN];
    int count = 0;
    int i, j;

    printf("Enter variable names (type END to stop):\n");

    while(scanf("%s", words[count]) == 1)
    {
        if(strcmp(words[count], "END") == 0)
            break;

        count++;
    }

    printf("\nMatching first 6 characters:\n");

    for(i = 0; i < count; i++)
    {
        for(j = i + 1; j < count; j++)
        {
            if(strncmp(words[i], words[j], 6) == 0)
            {
                printf("%s  %s\n", words[i], words[j]);
            }
        }
    }

    return 0;
}
