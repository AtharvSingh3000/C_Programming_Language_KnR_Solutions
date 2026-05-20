#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Simple bounded allocator wrapping real malloc */
#define MAX_ALLOC (1024 * 1024 * 256)  /* 256 MB limit */

static size_t total_allocated = 0;

typedef struct header {
    size_t size;     /* size of this block */
    int    magic;    /* validity check */
} Header;

#define MAGIC 0xDEADBEEF

void *safe_malloc(size_t nbytes)
{
    if (nbytes == 0) return NULL;
    if (nbytes > MAX_ALLOC) {
        fprintf(stderr, "safe_malloc: request too large: %zu\n", nbytes);
        return NULL;
    }
    if (total_allocated + nbytes > MAX_ALLOC) {
        fprintf(stderr, "safe_malloc: would exceed limit (%zu + %zu > %zu)\n",
                total_allocated, nbytes, (size_t)MAX_ALLOC);
        return NULL;
    }

    Header *p = malloc(sizeof(Header) + nbytes);
    if (!p) return NULL;

    p->size  = nbytes;
    p->magic = MAGIC;
    total_allocated += nbytes;
    return (void *)(p + 1);
}

void safe_free(void *ptr)
{
    if (!ptr) return;
    Header *p = (Header *)ptr - 1;
    if (p->magic != MAGIC) {
        fprintf(stderr, "safe_free: invalid pointer or double-free\n");
        return;
    }
    total_allocated -= p->size;
    p->magic = 0;
    free(p);
}

int main(void)
{
    void *p1 = safe_malloc(1000);
    printf("Allocated 1000 bytes. Total: %zu\n", total_allocated);

    void *p2 = safe_malloc(2000);
    printf("Allocated 2000 bytes. Total: %zu\n", total_allocated);

    safe_free(p1);
    printf("Freed 1000 bytes. Total: %zu\n", total_allocated);

    safe_free(p2);
    printf("Freed 2000 bytes. Total: %zu\n", total_allocated);

    /* Test oversized allocation */
    void *p3 = safe_malloc((size_t)MAX_ALLOC + 1);
    printf("Oversized alloc: %s\n", p3 ? "succeeded" : "rejected");
    return 0;
}
