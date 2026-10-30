#include "types.h"

struct Node {
    Node *p0;  // 0x0
    Node *p4;  // 0x4
    Node *p8;  // 0x8
};

extern "C" void fn_8_4DFAC(Node *self, Node **head) {
    Node *n = self->p0;
    if (*head == self) {
        *head = n;
    }
    self->p0 = n->p4;
    Node *p = n->p4;
    if (p != 0) {
        p->p8 = (Node *)((u32)self | ((u32)p->p8 & 1));
    }
    n->p8 = (Node *)(((u32)self->p8 & ~1) | ((u32)n->p8 & 1));
    Node *u = (Node *)((u32)self->p8 & ~1);
    if (self == u->p0) {
        u->p0 = n;
    } else {
        u->p4 = n;
    }
    n->p4 = self;
    self->p8 = (Node *)((u32)n | ((u32)self->p8 & 1));
}
