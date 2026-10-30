#include "types.h"

struct Node {
    Node *prev;  // 0x0
    Node *next;  // 0x4
    Node *up;    // 0x8
};

extern "C" void fn_8_4DF2C(Node *self, Node **head) {
    Node *n = self->next;
    if (*head == self) {
        *head = n;
    }
    self->next = n->prev;
    Node *p = n->prev;
    if (p != 0) {
        p->up = (Node *)((u32)self | ((u32)p->up & 1));
    }
    n->up = (Node *)(((u32)self->up & ~1) | ((u32)n->up & 1));
    Node *u = (Node *)((u32)self->up & ~1);
    if (self == u->prev) {
        u->prev = n;
    } else {
        u->next = n;
    }
    n->prev = self;
    self->up = (Node *)((u32)n | ((u32)self->up & 1));
}
