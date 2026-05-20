#include <stdio.h>

int strlen1(char *s);

int main()
{
    char s[] = "hello";

    printf("%d\n", strlen1(s));

    return 0;
}

int strlen1(char *s)
{
    char *p = s;

    while(*p)
        p++;

    return p - s;
}
