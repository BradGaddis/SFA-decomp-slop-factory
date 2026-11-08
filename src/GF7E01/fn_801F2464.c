#include "types.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

extern Node *fn_801F1818(u32 sz);
extern void fn_801F26FC(Node *n, u32 sz);

Node *fn_801F2464(Node **head, u32 size)
{
    Node *n;
    u32 sz;

    sz = (size + 0x1F) & ~7;
    if (sz < 0x10000) {
        sz = 0x10000;
    }
    n = fn_801F1818(sz);
    if (n == 0) {
        return 0;
    }
    fn_801F26FC(n, sz);
    if (*head != 0) {
        n->next = (*head)->next;
        n->next->prev = n;
        n->prev = *head;
        (*head)->next = n;
        *head = n;
    } else {
        *head = n;
        n->next = n;
        n->prev = n;
    }
    return n;
}
