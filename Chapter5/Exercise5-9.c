#include <stdio.h>

static const char daytab[2][13] = {
    {0,31,28,31,30,31,30,31,31,30,31,30,31},
    {0,31,29,31,30,31,30,31,31,30,31,30,31}
};

int day_of_year_ptr(int year, int month, int day)
{
    int leap = (year%4==0 && year%100!=0) || (year%400==0);
    const char *p = *(daytab + leap); /* pointer to row */
    int d = day;
    for (int i = 1; i < month; i++)
        d += *(p + i);
    return d;
}

void month_day_ptr(int year, int yearday, int *pm, int *pd)
{
    int leap = (year%4==0 && year%100!=0) || (year%400==0);
    const char *p = *(daytab + leap);
    int i;
    for (i = 1; yearday > *(p + i); i++)
        yearday -= *(p + i);
    *pm = i;
    *pd = yearday;
}

int main(void)
{
    int m, d;
    printf("%d\n", day_of_year_ptr(2024, 3, 1)); /* 61 */
    month_day_ptr(2024, 61, &m, &d);
    printf("month=%d day=%d\n", m, d);
    return 0;
}
