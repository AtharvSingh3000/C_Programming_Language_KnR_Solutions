#include <stdio.h>

#define MAXVAL 100

int sp = 0;
double val[MAXVAL];

void push(double f)
{
    val[sp++] = f;
}

double pop(void)
{
    return val[--sp];
}

double top(void)
{
    return val[sp - 1];
}

int main()
{
    push(10);
    push(20);

    printf("%f\n", top());

    return 0;
}
