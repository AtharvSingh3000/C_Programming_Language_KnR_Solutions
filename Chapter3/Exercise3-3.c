#include <stdio.h>

void expand(char s1[], char s2[]);

int main()
{
    char s1[] = "a-z";
    char s2[100];

    expand(s1, s2);

    printf("%s\n", s2);

    return 0;
}

void expand(char s1[], char s2[])
{
    int i, j, c;

    i = j = 0;

    while(s1[i] != '\0')
    {
        if(s1[i+1] == '-' && s1[i+2] != '\0')
        {
            for(c = s1[i]; c <= s1[i+2]; c++)
                s2[j++] = c;

            i += 3;
        }
        else
        {
            s2[j++] = s1[i++];
        }
    }

    s2[j] = '\0';
}
