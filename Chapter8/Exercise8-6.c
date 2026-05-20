#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *my_calloc(size_t n, size_t size)
{
    /* Check for overflow in n * size */
    if (n != 0 && size > (size_t)(-1) / n)
        return NULL;   /* would overflow */

    size_t total = n * size;
    void *p = malloc(total);
    if (p != NULL)
        memset(p, 0, total);
    return p;
}

int main(void)
{
    int *arr = my_calloc(10, sizeof(int));
    if (!arr) { printf("allocation failed\n"); return 1; }

    printf("calloc(10, int): ");
    for (int i = 0; i < 10; i++) printf("%d ", arr[i]);
    printf("\n");

    /* Compare with built-in calloc */
    double *darr = my_calloc(5, sizeof(double));
    printf("calloc(5, double): ");
    for (int i = 0; i < 5; i++) printf("%.1f ", darr[i]);
    printf("\n");

    free(arr); free(darr);
    return 0;
}
