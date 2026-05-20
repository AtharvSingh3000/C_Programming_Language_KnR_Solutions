#include <stdio.h>
#include <ctype.h>

int getfloat(float *pn);

int main()
{
    float n;

    printf("Enter a floating number: ");

    if(getfloat(&n))
        printf("Number = %.2f\n", n);

    return 0;
}

int getfloat(float *pn)
{
    int c, sign;
    float power;

    while(isspace(c = getchar()))
        ;

    if(!isdigit(c) && c != EOF && c != '+' &&
       c != '-' && c != '.')
        return 0;

    sign = (c == '-') ? -1 : 1;

    if(c == '+' || c == '-')
        c = getchar();

    for(*pn = 0.0; isdigit(c); c = getchar())
        *pn = 10.0 * *pn + (c - '0');

    if(c == '.')
        c = getchar();

    for(power = 1.0; isdigit(c); c = getchar())
    {
        *pn = 10.0 * *pn + (c - '0');
        power *= 10;
    }

    *pn = sign * *pn / power;

    return c;
}
