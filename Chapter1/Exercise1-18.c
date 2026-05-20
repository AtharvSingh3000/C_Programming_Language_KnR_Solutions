#include <stdio.h>

#define MAXLINE 1000

int getline1(char line[], int maxline);

int main()
{
    int len, i;
    char line[MAXLINE];

    while((len = getline1(line, MAXLINE)) > 0)
    {
        i = len - 1;

        while(i >= 0 &&
             (line[i] == ' ' ||
              line[i] == '\t' ||
              line[i] == '\n'))
        {
            --i;
        }

        if(i >= 0)
        {
            line[i+1] = '\n';
            line[i+2] = '\0';
            printf("%s", line);
        }
    }

    return 0;
}

int getline1(char s[], int lim)
{
    int c, i;

    for(i=0; i<lim-1 &&
       (c=getchar())!=EOF &&
       c!='\n'; ++i)
    {
        s[i] = c;
    }

    if(c == '\n')
        s[i++] = c;

    s[i] = '\0';

    return i;
}
