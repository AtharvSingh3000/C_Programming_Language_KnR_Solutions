#include <stdio.h>

#define TABSTOP 8

int main()
{
    int c, pos = 0, spaces;

    while((c = getchar()) != EOF)
    {
        if(c == '\t')
        {
            spaces = TABSTOP - (pos % TABSTOP);

            for(int i = 0; i < spaces; i++)
            {
                putchar(' ');
                pos++;
            }
        }
        else
        {
            putchar(c);

            if(c == '\n')
                pos = 0;
            else
                pos++;
        }
    }

    return 0;
}
