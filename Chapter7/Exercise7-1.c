#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int c;

    if(argc < 2)
    {
        printf("Usage: lower OR upper\n");
        return 1;
    }

    while((c = getchar()) != EOF)
    {
        if(strcmp(argv[1], "lower") == 0)
            putchar(tolower(c));

        else if(strcmp(argv[1], "upper") == 0)
            putchar(toupper(c));

        else
            putchar(c);
    }

    return 0;
}
