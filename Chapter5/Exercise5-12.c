#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int tabstops[200];
int ntabs = 0;

void set_default_tabs(int start, int step)
{
    for (int col = start; col < 200; col += step)
        tabstops[ntabs++] = col;
}

int next_tab(int col)
{
    for (int i = 0; i < ntabs; i++)
        if (tabstops[i] > col) return tabstops[i];
    return col + 8;
}

int main(int argc, char *argv[])
{
    int start = 1, step = 8;

    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') start = atoi(argv[i] + 1);
        else if (argv[i][0] == '+') step  = atoi(argv[i] + 1);
        else tabstops[ntabs++] = atoi(argv[i]);
    }

    if (ntabs == 0) set_default_tabs(start, step);

    int c, col = 0;
    while ((c = getchar()) != EOF) {
        if (c == '\t') {
            int stop = next_tab(col);
            while (col < stop) { putchar(' '); col++; }
        } else if (c == '\n') {
            putchar(c); col = 0;
        } else {
            putchar(c); col++;
        }
    }
    return 0;
}
