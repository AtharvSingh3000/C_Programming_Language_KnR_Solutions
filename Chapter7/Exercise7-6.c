#include <stdio.h>

int main()
{
    FILE *fp1, *fp2;
    char ch1, ch2;

    fp1 = fopen("file1.txt", "r");
    fp2 = fopen("file2.txt", "r");

    if(fp1 == NULL || fp2 == NULL)
    {
        printf("File error\n");
        return 1;
    }

    while((ch1 = fgetc(fp1)) != EOF &&
          (ch2 = fgetc(fp2)) != EOF)
    {
        if(ch1 != ch2)
        {
            printf("Files differ\n");
            break;
        }
    }

    fclose(fp1);
    fclose(fp2);

    return 0;
}
