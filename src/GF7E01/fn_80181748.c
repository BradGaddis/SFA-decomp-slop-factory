#include "types.h"

typedef struct Block Block;
struct Block {
    Block *next;
    Block *prev;
    u32 size;
};

void fn_80181748(Block *head, u8 *user) {
    Block *x = (Block *) (user - 0x20);
    Block *p;
    Block *n;

    x->prev->next = x->next;
    x->next->prev = x->prev;

    for (p = head->next; p != head; p = p->next) {
        if (x < p) {
            break;
        }
    }

    x->next = p;
    x->prev = p->prev;
    p->prev->next = x;
    p->prev = x;

    if (x->next == (Block *) ((u8 *) x + x->size)) {
        n = x->next;
        n->prev->next = n->next;
        n->next->prev = n->prev;
        x->size = x->size + n->size;
    }

    n = x->prev;
    if (x != (Block *) ((u8 *) n + n->size)) {
        return;
    }
    n->next = x->next;
    x->next->prev = x->prev;
    n->size = n->size + x->size;
}
