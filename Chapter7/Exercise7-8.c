#include <stdio.h>
#include <string.h>

#define LINES_PER_PAGE 22
#define LINE_LEN       80

void print_file(FILE *fp, const char *fname)
{
    char line[1000];
    int lineno = 0, pageno = 1, page_line = 0;

    /* Print first page header */
    printf("\f--- File: %-40s Page %d ---\n", fname, pageno++);
    page_line = 1;

    while (fgets(line, sizeof(line), fp)) {
        if (page_line >= LINES_PER_PAGE) {
            printf("\f--- File: %-40s Page %d ---\n", fname, pageno++);
            page_line = 1;
        }
        printf("%s", line);
        page_line++;
        lineno++;
    }
    printf("\n"); /* end of file spacing */
}

int main(int argc, char *argv[])
{
    if (argc == 1) {
        print_file(stdin, "stdin");
    } else {
        while (--argc > 0) {
            FILE *fp = fopen(*++argv, "r");
            if (!fp) {
                fprintf(stderr, "Cannot open %s\n", *argv);
                continue;
            }
            print_file(fp, *argv);
            fclose(fp);
        }
    }
    return 0;
}
