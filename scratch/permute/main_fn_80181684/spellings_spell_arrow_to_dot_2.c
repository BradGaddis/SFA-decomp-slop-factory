#include "types.h"

typedef struct Chunk {
    struct Chunk *fd;
    struct Chunk *bk;
    u32 size;
    u32 pad[5];
} Chunk;

void *fn_80181684(Chunk *bin, u32 req) {
    u32 newsize = req + 0x20;
    Chunk *q;
    Chunk *r;
    Chunk *n;
    Chunk *p;

    p = bin->fd;
    for (; p != bin; p = p->fd) {
        if ((*p).size < newsize) {
            continue;
        }
        if (p->size > newsize + 0x20) {
            r = (Chunk *) ((u8 *) p + req + 0x20);
            n = p->fd;
            r->fd = n;
            r->bk = n->bk;
            n->bk->fd = r;
            n->bk = r;
            r->size = p->size - newsize;
            p->size = newsize;
        }
        p->bk->fd = p->fd;
        p->fd->bk = p->bk;
        for (q = bin[1].fd; q != &bin[1]; q = q->fd) {
            if (p < q) {
                break;
            }
        }
        p->fd = q;
        p->bk = q->bk;
        q->bk->fd = p;
        q->bk = p;
        return (u8 *) p + 0x20;
    }
    return NULL;
}
