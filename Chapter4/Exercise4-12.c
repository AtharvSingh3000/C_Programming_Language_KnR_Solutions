#include <stdio.h>

void recursive_itoa(int n);

int main()
{
    recursive_itoa(12345);

    return 0;
}

void recursive_itoa(int n)
{
    if(n / 10)
        recursive_itoa(n / 10);

    putchar(n % 10 + '0');
}
