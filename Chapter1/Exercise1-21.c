#include <stdio.h>

#define TABSTOP 8

int main()
{
    int c, spacecount = 0, pos = 0;

    while((c = getchar()) != EOF)
    {
        if(c == ' ')
        {
            spacecount++;

            if((pos + spacecount) % TABSTOP == 0)
            {
                putchar('\t');
                spacecount = 0;
            }
        }
        else
        {
            while(spacecount > 0)
            {
                putchar(' ');
                spacecount--;
            }

            putchar(c);

            if(c == '\n')
                pos = 0;
            else
                pos++;
        }
    }

    return 0;
}
