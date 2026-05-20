#include <stdio.h>
#include <string.h>

void reverse(char s[]);
void itob(int n, char s[], int b);

int main()
{
    char s[100];

    itob(255, s, 16);

    printf("%s\n", s);

    return 0;
}

void itob(int n, char s[], int b)
{
    int i = 0;
    int digit;

    do
    {
        digit = n % b;

        s[i++] = (digit > 9)
                 ? digit - 10 + 'A'
                 : digit + '0';

    } while((n /= b) > 0);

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
