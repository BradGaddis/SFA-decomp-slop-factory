#include "types.h"

typedef struct {
    s16 v;
    u8 pad[4];
    u8 flag;
    u8 pad2[3];
    s8 cnt;
    u8 pad3;
} Rec;

typedef struct {
    Rec r[4];
} Item;

typedef struct {
    void *type;
    u32 unk4;
    Item *items;
    u8 pad[0xC];
} Hdr;

extern Hdr *lbl_80386450;

void fn_11_355CC(u32 arg0) {
    s32 i;
    s32 k;
    Item *it;
    Hdr *h;
    for (i = 0, *((s32 *) &h) = lbl_80386450; i < 8; i++, h++) {
        if (h->type != NULL) {
            if (h->type == (void *) arg0) {
                return;
            }
            for (k = 0; k < 0xC0; k += 3) {
                it = &h->items[k / 3];
                if (it->r[0].v + it->r[0].cnt != 0) {
                    it->r[0].flag |= 1;
                }
                if (it->r[1].v + it->r[1].cnt != 0) {
                    it->r[1].flag |= 1;
                }
                if (it->r[2].v + it->r[2].cnt != 0) {
                    it->r[2].flag |= 1;
                }
                if (it->r[3].v + it->r[3].cnt != 0) {
                    it->r[3].flag |= 1;
                }
            }
        }
    }
}
