#include "types.h"

typedef struct Node {
    u32 pad0;
    struct Node *next;
    u32 size;
} Node;

extern u32 fn_801F2518(void *p, u32 need);

u32 fn_801F22B0(u32 **head, u32 want, u32 *best) {
    Node *p;
    u32 need;
    u32 r;

    need = (want + 0xF) & 0xFFFFFFF8;
    if (need < 0x50) {
        need = 0x50;
    }
    *best = 0;
    p = (Node *) *head;
    if (p == NULL) {
        return 0;
    }
    do {
        if (need <= p->size) {
            r = fn_801F2518(p, need);
            if (r != 0) {
                *head = (u32 *) p;
                goto out;
            }
        }
        if (p->size > 8) {
            if (*best < p->size - 8) {
                *best = p->size - 8;
            }
        }
        p = p->next;
        if (p == (Node *) *head) {
            return 0;
        }
    } while (1);
out:
    return r + 8;
}
