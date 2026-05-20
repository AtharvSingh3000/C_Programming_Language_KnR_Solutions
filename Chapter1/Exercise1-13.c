#include <stdio.h>

int main()
{
    int c, i, length;
    int wordlen[10];

    for(i = 0; i < 10; i++)
        wordlen[i] = 0;

    length = 0;

    while((c = getchar()) != EOF)
    {
        if(c == ' ' || c == '\n' || c == '\t')
        {
            if(length > 0 && length < 10)
                wordlen[length]++;

            length = 0;
        }
        else
        {
            length++;
        }
    }

    for(i = 1; i < 10; i++)
    {
        printf("%d : ", i);

        for(int j = 0; j < wordlen[i]; j++)
            printf("*");

        printf("\n");
    }
}
