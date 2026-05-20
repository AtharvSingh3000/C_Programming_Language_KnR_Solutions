#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define EOF_VAL (-1)
#define BUFSIZE  512
#define OPEN_MAX  20

typedef struct _iobuf {
    int   cnt;      /* chars left in buffer */
    char *ptr;      /* next char position */
    char *base;     /* location of buffer */
    int   fd;       /* file descriptor */
    struct {
        unsigned int read  : 1;
        unsigned int write : 1;
        unsigned int unbuf : 1;
        unsigned int eof   : 1;
        unsigned int err   : 1;
    } flags;
} FILE2;

FILE2 _iob2[OPEN_MAX];

FILE2 *fopen2(const char *name, const char *mode)
{
    int fd, flags_val = 0;
    FILE2 *fp;

    if (*mode == 'r')      { fd = open(name, O_RDONLY); }
    else if (*mode == 'w') { fd = open(name, O_WRONLY|O_CREAT|O_TRUNC, 0666); }
    else if (*mode == 'a') { fd = open(name, O_WRONLY|O_CREAT|O_APPEND, 0666); }
    else return NULL;

    if (fd < 0) return NULL;

    for (fp = _iob2; fp < _iob2 + OPEN_MAX; fp++)
        if (fp->flags.read == 0 && fp->flags.write == 0) break;
    if (fp >= _iob2 + OPEN_MAX) { close(fd); return NULL; }

    fp->fd  = fd;
    fp->cnt = 0;
    fp->base = NULL;
    fp->flags.read  = (*mode == 'r') ? 1 : 0;
    fp->flags.write = (*mode != 'r') ? 1 : 0;
    fp->flags.unbuf = fp->flags.eof = fp->flags.err = 0;
    return fp;
}

int getc2(FILE2 *fp)
{
    if (fp->flags.eof || fp->flags.err) return EOF_VAL;
    if (fp->cnt-- > 0) return (unsigned char)*fp->ptr++;
    if (fp->base == NULL) fp->base = malloc(BUFSIZE);
    fp->ptr = fp->base;
    fp->cnt = read(fp->fd, fp->base, BUFSIZE);
    if (fp->cnt <= 0) { fp->flags.eof = 1; fp->cnt = 0; return EOF_VAL; }
    fp->cnt--;
    return (unsigned char)*fp->ptr++;
}

int main(void)
{
    FILE2 *fp = fopen2("/etc/hostname", "r");
    if (!fp) { printf("cannot open\n"); return 1; }
    int c;
    while ((c = getc2(fp)) != EOF_VAL) putchar(c);
    return 0;
}
