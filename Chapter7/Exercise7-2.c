#include <stdio.h>
#include <ctype.h>

int main()
{
    int c;

    while((c = getchar()) != EOF)
    {
        if(isprint(c))
            putchar(c);

        else
            printf("\\x%x", c);
    }

    return 0;
}
