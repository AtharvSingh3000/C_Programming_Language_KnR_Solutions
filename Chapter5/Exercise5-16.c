#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int dflag = 0;

int isdir(int c) { return isalnum(c) || c == ' ' || c == '\t'; }

int dircmp(const char *s1, const char *s2)
{
    while (*s1 && *s2) {
        while (*s1 && !isdir((unsigned char)*s1)) s1++;
        while (*s2 && !isdir((unsigned char)*s2)) s2++;
        if (*s1 && *s2) {
            if (*s1 != *s2) return (unsigned char)*s1 - (unsigned char)*s2;
            s1++; s2++;
        }
    }
    while (*s1 && !isdir((unsigned char)*s1)) s1++;
    while (*s2 && !isdir((unsigned char)*s2)) s2++;
    return (unsigned char)*s1 - (unsigned char)*s2;
}

int linecmp(const void *a, const void *b)
{
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;
    return dflag ? dircmp(s1, s2) : strcmp(s1, s2);
}

#define MAXLINES 5000
char *lineptr[MAXLINES];

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "-d") == 0) dflag = 1;

    char storage[MAXLINES*100];
    char *p = storage;
    char line[100];
    int nlines = 0;
    while (fgets(line, 100, stdin) && nlines < MAXLINES) {
        strcpy(p, line); lineptr[nlines++] = p; p += strlen(line)+1;
    }
    qsort(lineptr, nlines, sizeof(char *), linecmp);
    for (int i = 0; i < nlines; i++) printf("%s", lineptr[i]);
    return 0;
}
