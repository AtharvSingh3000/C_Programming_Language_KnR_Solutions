#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXLINES 5000
#define MAXLEN   500

static int field  = 0; /* 0 = whole line */
static int rflag  = 0;
static int nflag  = 0;

char *get_field(const char *line, int f)
{
    static char buf[MAXLEN];
    int i = 0, cur = 1;
    const char *p = line;

    /* skip to field f */
    while (*p && cur < f) {
        while (*p && !isspace((unsigned char)*p)) p++;
        while (*p &&  isspace((unsigned char)*p)) p++;
        cur++;
    }
    /* copy field */
    while (*p && !isspace((unsigned char)*p) && *p != '\n')
        buf[i++] = *p++;
    buf[i] = '\0';
    return buf;
}

int linecmp(const void *a, const void *b)
{
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;
    const char *f1 = (field > 0) ? get_field(s1, field) : s1;
    const char *f2 = (field > 0) ? get_field(s2, field) : s2;
    /* need copies since get_field uses static buf */
    char c1[MAXLEN], c2[MAXLEN];
    strcpy(c1, f1); strcpy(c2, f2);
    int res;
    if (nflag) {
        double v1 = atof(c1), v2 = atof(c2);
        res = (v1 < v2) ? -1 : (v1 > v2) ? 1 : 0;
    } else {
        res = strcmp(c1, c2);
    }
    return rflag ? -res : res;
}

char *lineptr[MAXLINES];

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            for (char *p = argv[i]+1; *p; p++) {
                if (*p == 'r') rflag = 1;
                if (*p == 'n') nflag = 1;
                if (*p == 'f' && *(p+1)) { field = atoi(p+1); break; }
            }
        }
    }
    char storage[MAXLINES*MAXLEN];
    char *p = storage;
    char line[MAXLEN];
    int nlines = 0;
    while (fgets(line, MAXLEN, stdin) && nlines < MAXLINES) {
        strcpy(p, line); lineptr[nlines++] = p; p += strlen(line)+1;
    }
    qsort(lineptr, nlines, sizeof(char *), linecmp);
    for (int i = 0; i < nlines; i++) printf("%s", lineptr[i]);
    return 0;
}

