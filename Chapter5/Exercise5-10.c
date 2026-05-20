#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int i;
    double result = 0;

    for(i = 1; i < argc; i++)
    {
        result += atof(argv[i]);
    }

    printf("Result = %.2f\n", result);

    return 0;
}
