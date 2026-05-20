#include <stdio.h>
#include <string.h>

void reverse(char s[]);
void itoa(int n, char s[], int width);

int main()
{
    char s[100];

    itoa(123, s, 8);

    printf("%s\n", s);

    return 0;
}

void itoa(int n, char s[], int width)
{
    int i = 0;

    do
    {
        s[i++] = n % 10 + '0';

    } while((n /= 10) > 0);

    while(i < width)
        s[i++] = ' ';

    s[i] = '\0';

    reverse(s);
}

void reverse(char s[])
{
    int i, j;
    char temp;

    for(i = 0, j = strlen(s)-1; i < j; i++, j--)
    {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }
}
