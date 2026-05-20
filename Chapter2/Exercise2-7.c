#include <stdio.h>

unsigned invert(unsigned x, int p, int n);

int main()
{
    printf("%u\n", invert(170, 4, 3));

    return 0;
}

unsigned invert(unsigned x, int p, int n)
{
    return x ^ (((1 << n) - 1) << (p+1-n));
}
