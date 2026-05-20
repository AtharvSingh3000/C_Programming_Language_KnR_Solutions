#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAXOP 100
#define NUMBER '0'

/* function declarations */
int getop(char s[]);
void push(double f);
double pop(void);

/* stack variables */
#define MAXVAL 100

int sp = 0;
double val[MAXVAL];

/* main program */
int main()
{
    int type;
    double op2;
    char s[MAXOP];

    printf("Enter RPN Expression:\n");

    while((type = getop(s)) != EOF)
    {
        switch(type)
        {
            case NUMBER:
                push(atof(s));
                break;

            case '+':
                push(pop() + pop());
                break;

            case '*':
                push(pop() * pop());
                break;

            case '-':
                op2 = pop();
                push(pop() - op2);
                break;

            case '/':
                op2 = pop();

                if(op2 != 0.0)
                    push(pop() / op2);
                else
                    printf("Error: division by zero\n");

                break;

            case '\n':
                printf("Result = %.2f\n", pop());
                break;

            default:
                printf("Error: unknown command %s\n", s);
                break;
        }
    }

    return 0;
}

/* push function */
void push(double f)
{
    if(sp < MAXVAL)
        val[sp++] = f;
    else
        printf("Error: stack full\n");
}

/* pop function */
double pop(void)
{
    if(sp > 0)
        return val[--sp];
    else
    {
        printf("Error: stack empty\n");
        return 0.0;
    }
}

/* getop without ungetch */
int getop(char s[])
{
    static int lastc = ' ';
    int i = 0;

    /* skip spaces and tabs */
    while((s[0] = lastc) == ' ' || lastc == '\t')
        lastc = getchar();

    s[1] = '\0';

    /* not a number */
    if(!isdigit(lastc) && lastc != '.')
    {
        int temp = lastc;
        lastc = getchar();
        return temp;
    }

    i = 0;

    /* collect integer part */
    if(isdigit(lastc))
    {
        do
        {
            s[i++] = lastc;
            lastc = getchar();

        } while(isdigit(lastc));
    }

    /* collect fraction part */
    if(lastc == '.')
    {
        s[i++] = lastc;

        while(isdigit(lastc = getchar()))
        {
            s[i++] = lastc;
        }
    }

    s[i] = '\0';

    return NUMBER;
}
