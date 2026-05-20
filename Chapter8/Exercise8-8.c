#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Simplified version of K&R allocator with bfree */
typedef long Align;

union header {
    struct {
        union header *ptr;  /* next block in free list */
        size_t size;        /* size of block in header units */
    } s;
    Align x; /* force alignment */
};

typedef union header Header;

static Header base;
static Header *freep = NULL;

void bfree(void *p, size_t n)
{
    Header *hp = (Header *)p;
    /* n must be >= sizeof(Header) */
    if (n < sizeof(Header)) return;

    hp->s.size = n / sizeof(Header);

    /* Insert into free list (simplified: just chain it) */
    if (freep == NULL) {
        base.s.ptr  = hp;
        base.s.size = 0;
        freep = &base;
        hp->s.ptr = freep;
    } else {
        hp->s.ptr = freep->s.ptr;
        freep->s.ptr = hp;
    }
    printf("bfree: added %zu bytes (%zu units) to free list\n",
           n, hp->s.size);
}

/* Static buffer to demonstrate bfree */
static char static_buf[4096];

int main(void)
{
    printf("Static buffer at %p, size %zu\n",
           (void*)static_buf, sizeof(static_buf));
    bfree(static_buf, sizeof(static_buf));

    /* The static buffer is now in our free list */
    printf("Free list initialized with static memory.\n");
    printf("In a full implementation, malloc() would draw from this pool.\n");
    return 0;
}
