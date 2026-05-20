#include <stdio.h>

float fahrToCelsius(int fahr)
{
    return (5.0/9.0) * (fahr - 32);
}

int main()
{
    int fahr;

    printf("Fahrenheit Celsius\n");

    for(fahr = 0; fahr <= 300; fahr += 20)
    {
        printf("%3d %6.1f\n",
               fahr,
               fahrToCelsius(fahr));
    }
}
