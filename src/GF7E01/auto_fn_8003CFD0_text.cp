#include "types.h"

struct Node;

struct Bucket {
    u8 pad00[8];
    Node *tail;          // 0x08
    u8 pad0C[0x14 - 0x0C];
    s32 count;           // 0x14
    u32 pad18;
};

struct Header {
    Node *head;          // 0x00
    Node *tail;          // 0x04
    u8 pad08[4];
    Bucket buckets[];    // 0x0C, stride 0x1C
};

struct Node {
    u32 state;           // 0x00
    u32 pad04;
    u16 refcount;        // 0x08
    u16 pad0A;
    u8 bucket;           // 0x0C
    u8 pad0D[3];
    Node *owner;         // 0x10
    Node *prev;          // 0x14
    Node *next;          // 0x18
    u32 pad1C;
    u32 pad20;
    u32 pad24;
    void (*cb)(Node *);  // 0x28
    u32 pad2C;
};

extern "C" s32 fn_8003CFD0(Header *h, Node *n) {
    s32 c;
    Bucket *b;
    Node *o;
    Node *p;

    if (n == 0) {
        return 0;
    }
    if (n->state + 0x10000 == 0xFFFF) {
        return 0;
    }
    if (n->refcount == 0) {
        b = &h->buckets[n->bucket];
        if (n->cb != 0) {
            n->cb(n);
        }
        b->tail->next = n;
        b->tail = n;
        if (n->prev != 0) {
            n->prev->next = n->next;
            if (n->owner != 0) {
                n->owner->refcount--;
            }
        } else {
            h->head = n->next;
        }
        if (n->next != 0) {
            n->next->prev = n->prev;
        } else {
            h->tail = n->prev;
        }
        b->count--;
        n->state = 0xFFFFFFFF;
        n->pad24 = 0;
        n->pad2C = 0;
    } else {
    b = &h->buckets[n->bucket];
    if (n->cb != 0) {
        n->cb(n);
    }
    b->tail->next = n;
    b->tail = n;
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->owner != 0) {
            n->owner->refcount--;
        }
    } else {
        h->head = n->next;
    }
    n->next->prev = n->prev;
    o = n->owner;
    c = n->refcount;
    p = n;
    while (c != 0) {
        p = p->next;
        if (p->owner == n) {
            p->owner = o;
            if (o != 0) {
                o->refcount++;
            }
        }
        c = (c + p->refcount) - 1;
    }
    b->count--;
    n->state = 0xFFFFFFFF;
    n->pad24 = 0;
    n->pad2C = 0;
    }
    return 1;
}
