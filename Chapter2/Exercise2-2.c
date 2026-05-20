#include <stdio.h>

int main()
{
    int i = 0;
    int lim = 100;
    int c;
    char s[100];

    while(i < lim - 1)
    {
        c = getchar();

        if(c == EOF)
            break;

        if(c == '\n')
            break;

        s[i] = c;
        ++i;
    }

    s[i] = '\0';

    printf("%s\n", s);

    return 0;
}
