#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BUFSIZE 100
static char buf[BUFSIZE];
static int bufp = 0;
int getch(void) { return (bufp>0)?buf[--bufp]:getchar(); }
void ungetch(int c) { if(bufp<BUFSIZE) buf[bufp++]=c; }

int getword(char *word, int lim)
{
    int c;
    char *w = word;

    while (isspace(c = getch()))
        ;

    if (c == EOF) { *w = '\0'; return EOF; }

    /* preprocessor line: skip to end of line */
    if (c == '#') {
        while ((c = getch()) != '\n' && c != EOF)
            ;
        *w = '\0'; return '#';
    }

    /* string literal: skip contents */
    if (c == '"') {
        int prev = 0;
        while ((c = getch()) != EOF) {
            if (c == '"' && prev != '\\') break;
            prev = c;
        }
        *w = '\0'; return '"';
    }

    /* comment: skip /* ... */
    if (c == '/') {
        int next = getch();
        if (next == '*') {
            int p = 0;
            while ((c = getch()) != EOF) {
                if (p == '*' && c == '/') break;
                p = c;
            }
            *w = '\0'; return ' ';
        }
        ungetch(next);
    }

    /* identifier (letters, digits, underscores) */
    if (isalpha(c) || c == '_') {
        for (*w++ = c; --lim > 0; ) {
            c = getch();
            if (isalnum(c) || c == '_')
                *w++ = c;
            else {
                ungetch(c); break;
            }
        }
        *w = '\0';
        return word[0];
    }

    word[0] = c; word[1] = '\0';
    return c;
}

int main(void)
{
    char word[100];
    int c;
    while ((c = getword(word, 100)) != EOF)
        if (isalpha(word[0]) || word[0] == '_')
            printf("word: %s\n", word);
    return 0;
}
