#include <stdio.h>
#include <string.h>

int main()
{
    char word[100];
    int line = 1;

    printf("Enter text (Ctrl+D to stop):\n");

    while(scanf("%s", word) != EOF)
    {
        printf("Word: %-10s Line: %d\n", word, line);

        if(strchr(word, '\n'))
            line++;
    }

    return 0;
}
