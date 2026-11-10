#include "types.h"

typedef struct LNode {
    struct LNode *next;  // 0x00
    struct LNode *prev;  // 0x04
    u8 pad[0x38];        // 0x08, node stride is 0x40
} LNode;

typedef struct LList {
    LNode *nodes;        // 0x00
    LNode  head;         // 0x04
    LNode  free;         // 0x44
    u32    num;          // 0x84
    u32    count;        // 0x88
} LList;

void fn_8017F164(LList *p) {
    u32 n = p->num;
    LNode *node = p->nodes;
    LNode *prev = &p->head;
    for (; n != 0; n--) {
        prev->next = node;
        node->prev = prev;
        prev = node++;
    }
    node = &p->head;
    prev->next = node;
    node->prev = prev;
    p->free.next = &p->free;
    p->free.prev = &p->free;
    p->count = 0;
}
