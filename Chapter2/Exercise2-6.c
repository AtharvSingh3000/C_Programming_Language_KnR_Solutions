#include <stdio.h>

unsigned setbits(unsigned x, int p, int n, unsigned y);

int main()
{
    printf("%u\n", setbits(170, 4, 3, 5));

    return 0;
}

unsigned setbits(unsigned x, int p, int n, unsigned y)
{
    unsigned mask;

    mask = ((1 << n) - 1);

    return (x & ~(mask << (p+1-n)))
           | ((y & mask) << (p+1-n));
}
