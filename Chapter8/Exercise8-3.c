#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define BUFSIZE  512
#define OPEN_MAX  20
#define EOF_VAL  (-1)

typedef struct _iobuf {
    int cnt; char *ptr; char *base; int fd;
    struct { unsigned read:1; unsigned write:1; unsigned eof:1; unsigned err:1; } flags;
} FILE3;

FILE3 _iob3[OPEN_MAX];

int _flushbuf(int c, FILE3 *fp)
{
    int bufsize;
    if (fp->flags.write == 0 || fp->flags.err) return EOF_VAL;

    if (fp->base == NULL) {
        fp->base = malloc(BUFSIZE);
        if (!fp->base) { fp->flags.err = 1; return EOF_VAL; }
        fp->ptr = fp->base;
        fp->cnt = BUFSIZE - 1;
        bufsize = BUFSIZE;
    } else {
        bufsize = fp->ptr - fp->base;
        if (write(fp->fd, fp->base, bufsize) != bufsize) {
            fp->flags.err = 1; return EOF_VAL;
        }
        fp->ptr = fp->base;
        fp->cnt = BUFSIZE - 1;
    }
    *fp->ptr++ = c; fp->cnt--;
    return (unsigned char)c;
}

int fflush3(FILE3 *fp)
{
    if (fp->flags.write && fp->base && fp->ptr > fp->base) {
        int n = fp->ptr - fp->base;
        if (write(fp->fd, fp->base, n) != n) {
            fp->flags.err = 1; return EOF_VAL;
        }
        fp->ptr = fp->base;
        fp->cnt = BUFSIZE;
    }
    return 0;
}

int fclose3(FILE3 *fp)
{
    int rc = fflush3(fp);
    free(fp->base);
    fp->base = fp->ptr = NULL;
    fp->cnt = 0;
    fp->flags.read = fp->flags.write = 0;
    close(fp->fd);
    return rc;
}

int main(void) {
    printf("_flushbuf, fflush, fclose implemented.\n");
    printf("These work together with the custom FILE3 implementation.\n");
    return 0;
}
