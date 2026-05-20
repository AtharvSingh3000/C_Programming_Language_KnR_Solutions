#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int tabstop = 8;

    if(argc > 1)
        tabstop = atoi(argv[1]);

    printf("Tab stop = %d\n", tabstop);

    return 0;
}
