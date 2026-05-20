#include <stdio.h>

char *my_strncpy(char *s, const char *t, int n)
{
    char *s0 = s;
    while (n-- > 0 && (*s++ = *t++))
        ;
    while (n-- > 0)  /* pad with \0 */
        *s++ = '\0';
    return s0;
}

char *my_strncat(char *s, const char *t, int n)
{
    char *s0 = s;
    while (*s) s++;  /* go to end of s */
    while (n-- > 0 && (*s = *t++))
        s++;
    *s = '\0';
    return s0;
}

int my_strncmp(const char *s, const char *t, int n)
{
    for (; n > 0; s++, t++, n--) {
        if (*s != *t) return *s - *t;
        if (*s == '\0') return 0;
    }
    return 0;
}

int main(void)
{
    char buf[50];
    my_strncpy(buf, "hello world", 5); buf[5] = '\0';
    printf("strncpy: %s\n", buf);

    char buf2[50] = "hello";
    my_strncat(buf2, " world", 4);
    printf("strncat: %s\n", buf2);

    printf("strncmp: %d\n", my_strncmp("hello", "helloX", 5)); /* 0 */
    printf("strncmp: %d\n", my_strncmp("abc", "abd", 3));      /* <0 */
    return 0;
}
