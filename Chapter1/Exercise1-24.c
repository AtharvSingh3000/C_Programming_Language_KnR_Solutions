#include <stdio.h>

int main()
{
    int c;
    int parentheses = 0;
    int brackets = 0;
    int braces = 0;

    while((c = getchar()) != EOF)
    {
        if(c == '(')
            parentheses++;

        else if(c == ')')
            parentheses--;

        else if(c == '[')
            brackets++;

        else if(c == ']')
            brackets--;

        else if(c == '{')
            braces++;

        else if(c == '}')
            braces--;
    }

    if(parentheses == 0)
        printf("Parentheses balanced\n");
    else
        printf("Parentheses NOT balanced\n");

    if(brackets == 0)
        printf("Brackets balanced\n");
    else
        printf("Brackets NOT balanced\n");

    if(braces == 0)
        printf("Braces balanced\n");
    else
        printf("Braces NOT balanced\n");

    return 0;
}
