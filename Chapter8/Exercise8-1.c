

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>   /* only for perror */

#define BUFSIZE 4096

void copyfd(int in, int out)
{
    char buf[BUFSIZE];
    int n;
    while ((n = read(in, buf, BUFSIZE)) > 0)
        write(out, buf, n);
}

int main(int argc, char *argv[])
{
    int fd;

    if (argc == 1) {
        copyfd(0, 1); /* stdin to stdout */
    } else {
        while (--argc > 0) {
            if ((fd = open(*++argv, O_RDONLY)) < 0) {
                perror(*argv);
                continue;
            }
            copyfd(fd, 1);
            close(fd);
        }
    }
    return 0;
}
