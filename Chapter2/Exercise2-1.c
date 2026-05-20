#include <stdio.h>
#include <limits.h>
#include <float.h>

int main()
{
    printf("SIGNED CHAR: %d to %d\n", SCHAR_MIN, SCHAR_MAX);
    printf("UNSIGNED CHAR: 0 to %u\n", UCHAR_MAX);

    printf("SIGNED SHORT: %d to %d\n", SHRT_MIN, SHRT_MAX);
    printf("UNSIGNED SHORT: 0 to %u\n", USHRT_MAX);

    printf("SIGNED INT: %d to %d\n", INT_MIN, INT_MAX);
    printf("UNSIGNED INT: 0 to %u\n", UINT_MAX);

    printf("SIGNED LONG: %ld to %ld\n", LONG_MIN, LONG_MAX);
    printf("UNSIGNED LONG: 0 to %lu\n", ULONG_MAX);

    return 0;
}
