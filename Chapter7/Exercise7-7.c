#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXLINE 1000

int strindex(const char *s, const char *t)
{
    int i, j, k;
    for (i = 0; s[i] != '\0'; i++) {
        for (j=i, k=0; t[k]!='\0' && s[j]==t[k]; j++, k++) ;
        if (t[k] == '\0') return i;
    }
    return -1;
}

void grep(FILE *fp, const char *fname, const char *pattern, int except, int nfiles)
{
    char line[MAXLINE];
    int lineno = 0, found = 0;

    while (fgets(line, MAXLINE, fp)) {
        lineno++;
        int match = strindex(line, pattern) >= 0;
        if ((match && !except) || (!match && except)) {
            if (nfiles > 1) printf("%s:", fname);
            printf("%d: %s", lineno, line);
            found++;
        }
    }
}

int main(int argc, char *argv[])
{
    int except = 0, c, nfiles;
    char *pattern;

    while (--argc > 0 && (*++argv)[0] == '-') {
        while ((c = *++argv[0])) {
            if (c == 'x') except = 1;
        }
    }
    if (argc <= 0) { fprintf(stderr, "usage: grep [-x] pattern [file ...]\n"); return 1; }
    pattern = *argv++; argc--;
    nfiles = argc;

    if (argc == 0) {
        grep(stdin, "stdin", pattern, except, 1);
    } else {
        while (argc-- > 0) {
            FILE *fp = fopen(*argv, "r");
            if (!fp) { fprintf(stderr, "Cannot open %s\n", *argv); argv++; continue; }
            grep(fp, *argv, pattern, except, nfiles);
            fclose(fp); argv++;
        }
    }
    return 0;
}
