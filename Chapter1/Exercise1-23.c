#include <stdio.h>

int main()
{
    int c, d;

    while((c = getchar()) != EOF)
    {
        if(c == '/')
        {
            d = getchar();

            if(d == '/')
            {
                while((c = getchar()) != '\n' && c != EOF)
                    ;

                putchar('\n');
            }
            else if(d == '*')
            {
                while(1)
                {
                    c = getchar();

                    if(c == '*')
                    {
                        if((c = getchar()) == '/')
                            break;
                    }

                    if(c == EOF)
                        break;
                }
            }
            else
            {
                putchar(c);
                putchar(d);
            }
        }
        else
        {
            putchar(c);
        }
    }

    return 0;
}
