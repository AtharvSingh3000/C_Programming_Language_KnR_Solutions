#include <stdio.h>

static const char daytab[2][13] = {
    {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
    {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};

int is_leap(int year)
{
    return (year%4==0 && year%100!=0) || (year%400==0);
}

int day_of_year(int year, int month, int day)
{
    if (year < 1 || month < 1 || month > 12 || day < 1)
        return -1;
    int leap = is_leap(year);
    if (day > daytab[leap][month])
        return -1;
    int d = 0;
    for (int i = 1; i < month; i++)
        d += daytab[leap][i];
    return d + day;
}

int month_day(int year, int yearday, int *pmonth, int *pday)
{
    if (year < 1 || yearday < 1) return -1;
    int leap = is_leap(year);
    int maxday = leap ? 366 : 365;
    if (yearday > maxday) return -1;
    int i;
    for (i = 1; yearday > daytab[leap][i]; i++)
        yearday -= daytab[leap][i];
    *pmonth = i;
    *pday   = yearday;
    return 0;
}

int main(void)
{
    int m, d;
    printf("day_of_year(2024,3,1) = %d\n", day_of_year(2024,3,1));
    printf("day_of_year(2023,2,29)= %d (invalid)\n", day_of_year(2023,2,29));
    printf("day_of_year(2024,2,29)= %d (valid, leap)\n", day_of_year(2024,2,29));
    month_day(2024, 61, &m, &d);
    printf("month_day(2024,61) = month %d day %d\n", m, d);
    return 0;
}
