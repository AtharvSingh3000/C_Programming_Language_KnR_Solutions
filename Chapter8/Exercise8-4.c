#include <unistd.h>
#include <stdio.h>

#define BUFSIZE  512
#define EOF_VAL  (-1)

typedef struct {
    int cnt; char *ptr; char *base; int fd;
    struct { unsigned read:1; unsigned write:1; unsigned eof:1; unsigned err:1; } flags;
} FILE4;

int fseek4(FILE4 *fp, long offset, int origin)
{
    /* Flush write buffer if needed */
    if (fp->flags.write && fp->base && fp->ptr > fp->base) {
        int n = fp->ptr - fp->base;
        if (write(fp->fd, fp->base, n) != n) return -1;
    }

    /* For read mode, adjust offset for already-buffered data */
    if (fp->flags.read && fp->cnt > 0 && origin == SEEK_CUR)
        offset -= fp->cnt; /* back up for buffered but unread chars */

    /* Reset buffer state */
    fp->cnt = 0;
    fp->ptr = fp->base;
    fp->flags.eof = 0;

    /* Perform the actual seek */
    return (lseek(fp->fd, offset, origin) < 0) ? -1 : 0;
}

long ftell4(FILE4 *fp)
{
    long pos = lseek(fp->fd, 0L, SEEK_CUR);
    if (fp->flags.read && fp->cnt > 0)
        pos -= fp->cnt;  /* adjust for buffered chars */
    return pos;
}

int main(void)
{
    printf("fseek4 and ftell4 implemented.\n");
    printf("They wrap lseek() and coordinate with the buffer.\n");
    return 0;
}
