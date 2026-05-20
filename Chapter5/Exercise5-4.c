#include <stdio.h>

int strend(char *s, char *t);

int main()
{
    char s[] = "programming";
    char t[] = "ming";

    printf("%d\n", strend(s, t));

    return 0;
}

int strend(char *s, char *t)
{
    char *bs = s;
    char *bt = t;

    while(*s)
        s++;

    while(*t)
        t++;

    while(t > bt && s > bs)
    {
        if(*--s != *--t)
            return 0;
    }

    return 1;
}
