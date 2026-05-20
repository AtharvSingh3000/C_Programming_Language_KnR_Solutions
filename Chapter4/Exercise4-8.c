#include <stdio.h>

int buf = EOF;     // buffer for one character

/* get a character */
int getch(void)
{
    int c;

    if(buf != EOF)
    {
        c = buf;
        buf = EOF;
        return c;
    }
    else
    {
        return getchar();
    }
}

/* push character back on input */
void ungetch(int c)
{
    if(buf != EOF)
    {
        printf("ungetch: too many characters\n");
    }
    else
    {
        buf = c;
    }
}

int main()
{
    int c;

    c = getchar();

    printf("Original character: %c\n", c);

    ungetch(c);

    printf("Character after pushback: %c\n", getch());

    return 0;
}
