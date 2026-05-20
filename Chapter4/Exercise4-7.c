#include <stdio.h>
#include <string.h>

#define BUFSIZE 100

char buf[BUFSIZE];
int bufp = 0;

void ungetch(int c)
{
    if(bufp < BUFSIZE)
        buf[bufp++] = c;
}

void ungets(char s[])
{
    int i;

    for(i = strlen(s)-1; i >= 0; i--)
        ungetch(s[i]);
}

int main()
{
    ungets("hello");

    while(bufp > 0)
        putchar(buf[--bufp]);

    return 0;
}
