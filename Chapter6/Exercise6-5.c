#include <stdio.h>
#include <string.h>

struct nlist
{
    char name[50];
    char defn[50];
};

struct nlist table[100];
int count = 0;

void install(char *name, char *defn)
{
    strcpy(table[count].name, name);
    strcpy(table[count].defn, defn);
    count++;
}

void undef(char *name)
{
    int i, j;

    for(i = 0; i < count; i++)
    {
        if(strcmp(table[i].name, name) == 0)
        {
            for(j = i; j < count - 1; j++)
            {
                table[j] = table[j+1];
            }

            count--;

            printf("Deleted: %s\n", name);
            return;
        }
    }

    printf("Not Found\n");
}

int main()
{
    install("PI", "3.14");
    install("MAX", "100");

    undef("PI");

    return 0;
}
