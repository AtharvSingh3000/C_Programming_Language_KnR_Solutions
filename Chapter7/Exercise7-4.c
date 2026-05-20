#include <stdio.h>
#include <stdarg.h>

void minscanf(char *fmt, ...);

int main()
{
    int age;
    char name[50];

    minscanf("%s %d", name, &age);

    printf("Name=%s Age=%d\n", name, age);

    return 0;
}

void minscanf(char *fmt, ...)
{
    va_list ap;
    char *p;

    va_start(ap, fmt);

    for(p = fmt; *p; p++)
    {
        if(*p != '%')
            continue;

        switch(*++p)
        {
            case 'd':
            {
                int *ival = va_arg(ap, int *);
                scanf("%d", ival);
                break;
            }

            case 's':
            {
                char *sval = va_arg(ap, char *);
                scanf("%s", sval);
                break;
            }
        }
    }

    va_end(ap);
}
