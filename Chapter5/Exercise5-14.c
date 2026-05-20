#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINES 5000
#define MAXLEN   1000

static int reverse_order = 0;
static int numeric_sort  = 0;

char *lineptr[MAXLINES];
int nlines;

int numcmp(const char *s1, const char *s2)
{
    double v1 = atof(s1), v2 = atof(s2);
    if (v1 < v2) return -1;
    if (v1 > v2) return  1;
    return 0;
}

int linecmp(const void *a, const void *b)
{
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;
    int res = numeric_sort ? numcmp(s1, s2) : strcmp(s1, s2);
    return reverse_order ? -res : res;
}

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-r") == 0) reverse_order = 1;
        if (strcmp(argv[i], "-n") == 0) numeric_sort  = 1;
    }

    char storage[MAXLINES * MAXLEN];
    char *p = storage;
    nlines = 0;
    char line[MAXLEN];
    while (fgets(line, MAXLEN, stdin) && nlines < MAXLINES) {
        strcpy(p, line);
        lineptr[nlines++] = p;
        p += strlen(line) + 1;
    }

    qsort(lineptr, nlines, sizeof(char *), linecmp);

    for (int i = 0; i < nlines; i++)
        printf("%s", lineptr[i]);
    return 0;
}
