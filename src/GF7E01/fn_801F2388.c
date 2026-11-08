#include "types.h"
typedef struct Node { struct Node *next; struct Node *prev; u32 size; } Node;
extern Node *fn_801F2464(Node **head, u32 sz);
extern void *fn_801F2518(Node *n, u32 sz);
void *fn_801F2388(Node **head, u32 size)
{
    Node *p; Node *q; u32 sz; void *r;
    sz = (size + 0xF) & ~7;
    if (sz < 0x50) { sz = 0x50; }
    q = *head;
    if (q != 0) goto skip;
    if (q != 0) goto skip;
    q = fn_801F2464(head, sz);
skip:
    p = q;
    if (q == 0) { return 0; }
    for (;;) {
        if (sz <= p->size) { r = fn_801F2518(p, sz); if (r != 0) { *head = p; goto plus8; } }
        p = p->prev;
        if (p == *head) { break; }
    }
    p = fn_801F2464(head, sz);
    if (p == 0) { return 0; }
    r = fn_801F2518(p, sz);
plus8:
    return (u8 *)r + 8;
}
