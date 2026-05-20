#include <stdio.h>
#include <string.h>

struct wordfreq
{
    char word[50];
    int count;
};

int main()
{
    struct wordfreq w[100];
    int n = 0;
    int i, j;
    char temp[50];
    int found;

    char input[100];

    printf("Enter words (END to stop):\n");

    while(scanf("%s", input) == 1)
    {
        if(strcmp(input, "END") == 0)
            break;

        found = 0;

        for(i = 0; i < n; i++)
        {
            if(strcmp(w[i].word, input) == 0)
            {
                w[i].count++;
                found = 1;
                break;
            }
        }

        if(!found)
        {
            strcpy(w[n].word, input);
            w[n].count = 1;
            n++;
        }
    }

    for(i = 0; i < n; i++)
    {
        for(j = i+1; j < n; j++)
        {
            if(w[i].count < w[j].count)
            {
                struct wordfreq t = w[i];
                w[i] = w[j];
                w[j] = t;
            }
        }
    }

    printf("\nWord Frequencies:\n");

    for(i = 0; i < n; i++)
    {
        printf("%s : %d\n", w[i].word, w[i].count);
    }

    return 0;
}
