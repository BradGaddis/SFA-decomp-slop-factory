#include "types.h"

typedef struct {
    u8 pad0[8];
    u16 f8;
    u8 pad1[0x98];
    s16 in[4];
    s16 out[4];
} Obj;

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern void fn_8003CE84(void *a, void *b);

void fn_80029044(Obj *p) {
    s32 i;
    s16 v;

    if (p->f8 != 0 && (lbl_802A2B60[0x142] == 2 || lbl_802A2B60[0x142] == 8)) {
        fn_8003CE84(lbl_802B2900, p);
    }
    for (i = 0; i < 4; i++) {
        v = p->in[i];
        if (v > 3) {
            p->out[i] = v - 3;
        }
        p->in[i] = 0;
    }
}
