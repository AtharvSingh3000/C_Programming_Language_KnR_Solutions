#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int rflag = 0, nflag = 0, fflag = 0;

int numcmp(const char *s1, const char *s2)
{
    double v1 = atof(s1), v2 = atof(s2);
    return (v1 < v2) ? -1 : (v1 > v2) ? 1 : 0;
}

int foldcmp(const char *s1, const char *s2)
{
    for (; *s1 && *s2; s1++, s2++) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) return c1 - c2;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

int linecmp(const void *a, const void *b)
{
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;
    int res;
    if      (nflag) res = numcmp(s1, s2);
    else if (fflag) res = foldcmp(s1, s2);
    else            res = strcmp(s1, s2);
    return rflag ? -res : res;
}

#define MAXLINES 5000
char *lineptr[MAXLINES];
int nlines;

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-r") == 0) rflag = 1;
        if (strcmp(argv[i], "-n") == 0) nflag = 1;
        if (strcmp(argv[i], "-f") == 0) fflag = 1;
    }
    char storage[MAXLINES*200];
    char *p = storage;
    char line[200];
    nlines = 0;
    while (fgets(line, 200, stdin) && nlines < MAXLINES) {
        strcpy(p, line); lineptr[nlines++] = p; p += strlen(line)+1;
    }
    qsort(lineptr, nlines, sizeof(char *), linecmp);
    for (int i = 0; i < nlines; i++) printf("%s", lineptr[i]);
    return 0;
}
