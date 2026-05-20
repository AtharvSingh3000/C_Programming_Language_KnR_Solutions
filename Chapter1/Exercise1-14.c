#include <stdio.h>

int main()
{
    int c, i;
    int freq[128];

    for(i = 0; i < 128; i++)
        freq[i] = 0;

    while((c = getchar()) != EOF)
    {
        freq[c]++;
    }

    for(i = 0; i < 128; i++)
    {
        if(freq[i] > 0)
        {
            printf("%c : ", i);

            for(int j = 0; j < freq[i]; j++)
                printf("*");

            printf("\n");
        }
    }
}
