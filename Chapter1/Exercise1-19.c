#include <stdio.h>
#include <string.h>

void reverse(char s[]);

int main()
{
    char str[] = "hello";

    reverse(str);

    printf("%s\n", str);

    return 0;
}

void reverse(char s[])
{
    int i, j;
    char temp;

    j = strlen(s) - 1;

    for(i = 0; i < j; i++, j--)
    {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }
}
