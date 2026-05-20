#include <stdio.h>

unsigned rightrot(unsigned x, int n);

int main()
{
    printf("%u\n", rightrot(16, 2));

    return 0;
}

unsigned rightrot(unsigned x, int n)
{
    int bits = sizeof(unsigned) * 8;

    return (x >> n) | (x << (bits - n));
}
