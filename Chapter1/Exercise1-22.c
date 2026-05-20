#include <stdio.h>

#define MAXCOL 20

int main()
{
    int c, col = 0;

    while((c = getchar()) != EOF)
    {
        if(col >= MAXCOL && c == ' ')
        {
            putchar('\n');
            col = 0;
        }
        else
        {
            putchar(c);

            if(c == '\n')
                col = 0;
            else
                col++;
        }
    }

    return 0;
}
