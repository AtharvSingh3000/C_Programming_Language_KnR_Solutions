#include <stdio.h>

void unescape(char s[], char t[]);

int main()
{
    char t[] = "Hello\\tWorld\\n";
    char s[100];

    unescape(s, t);

    printf("%s", s);

    return 0;
}

void unescape(char s[], char t[])
{
    int i, j;

    for(i = j = 0; t[i] != '\0'; i++)
    {
        if(t[i] == '\\')
        {
            switch(t[++i])
            {
                case 'n':
                    s[j++] = '\n';
                    break;

                case 't':
                    s[j++] = '\t';
                    break;

                default:
                    s[j++] = t[i];
            }
        }
        else
        {
            s[j++] = t[i];
        }
    }

    s[j] = '\0';
}
