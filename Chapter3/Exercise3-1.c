#include <stdio.h>

int binsearch(int x, int v[], int n);

int main()
{
    int arr[] = {1,3,5,7,9,11,13,15};
    int n = 8;

    printf("%d\n", binsearch(11, arr, n));

    return 0;
}

int binsearch(int x, int v[], int n)
{
    int low, high, mid;

    low = 0;
    high = n - 1;

    while(low <= high)
    {
        mid = (low + high) / 2;

        if(x < v[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }

    if(v[mid] == x)
        return mid;

    return -1;
}
