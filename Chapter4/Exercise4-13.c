#include <stdio.h>
#include <string.h>

void reverse(char s[], int left, int right);

int main()
{
    char s[] = "hello";

    reverse(s, 0, strlen(s)-1);

    printf("%s\n", s);

    return 0;
}

void reverse(char s[], int left, int right)
{
    char temp;

    if(left >= right)
        return;

    temp = s[left];
    s[left] = s[right];
    s[right] = temp;

    reverse(s, left+1, right-1);
}
