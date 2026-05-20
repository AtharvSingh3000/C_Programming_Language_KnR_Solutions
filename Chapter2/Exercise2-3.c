#include <stdio.h>

int htoi(char s[]);

int main()
{
    char hex[] = "0x1A";

    printf("%d\n", htoi(hex));

    return 0;
}

int htoi(char s[])
{
    int i = 0;
    int n = 0;

    if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        i = 2;

    for(; s[i] != '\0'; ++i)
    {
        if(s[i] >= '0' && s[i] <= '9')
            n = 16 * n + (s[i] - '0');

        else if(s[i] >= 'a' && s[i] <= 'f')
            n = 16 * n + (s[i] - 'a' + 10);

        else if(s[i] >= 'A' && s[i] <= 'F')
            n = 16 * n + (s[i] - 'A' + 10);
    }

    return n;
}
