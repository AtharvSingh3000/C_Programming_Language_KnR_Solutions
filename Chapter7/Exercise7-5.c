#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAXVAL 100

double val[MAXVAL];
int sp = 0;

void push(double v) { if (sp < MAXVAL) val[sp++] = v; }
double pop(void)    { return (sp > 0) ? val[--sp] : 0.0; }

int main(void)
{
    char token[100];
    double v;

    printf("RPN Calculator (type 'q' to quit)\n");

    while (scanf("%s", token) == 1) {
        if (strcmp(token, "q") == 0) break;

        if (sscanf(token, "%lf", &v) == 1) {
            push(v);
        } else if (strlen(token) == 1) {
            double op2;
            switch (token[0]) {
            case '+': push(pop() + pop()); break;
            case '-': op2 = pop(); push(pop() - op2); break;
            case '*': push(pop() * pop()); break;
            case '/': op2 = pop(); if (op2) push(pop() / op2); break;
            case '=': printf("= %g\n", val[sp > 0 ? sp-1 : 0]); break;
            default: printf("unknown op: %s\n", token); break;
            }
        } else {
            printf("unknown token: %s\n", token);
        }
    }
    return 0;
}
