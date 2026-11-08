#include "types.h"
typedef struct Item { u8 pad[0x24]; } Item;
typedef struct Elem { u8 pad0[0xC]; Item *items; Item *itemsEnd; u8 pad1[0x24]; } Elem;
typedef struct Vec { u8 pad[4]; u32 count; Elem *data; } Vec;

void fn_8_40A6C(Vec *v) {
    Elem *e = v->data + v->count;
    Elem *base = v->data;
    while (e-- > base) {
        if (e != 0 && (u8 *)e + 0xC != 0) {
            Item *end = e->itemsEnd;
            Item *p = e->items;
            while (p != end) p++;
        }
    }
    v->count = 0;
}
