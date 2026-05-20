#include <stdio.h>

#define MAXLINE 1000

char line[MAXLINE];
int pos = 0;

int getline1(void)
{
    int c, i = 0;

    while((c = getchar()) != EOF &&
          c != '\n')
    {
        line[i++] = c;
    }

    if(c == '\n')
        line[i++] = c;

    line[i] = '\0';

    return i;
}

int main()
{
    getline1();

    printf("%s", line);

    return 0;
}
