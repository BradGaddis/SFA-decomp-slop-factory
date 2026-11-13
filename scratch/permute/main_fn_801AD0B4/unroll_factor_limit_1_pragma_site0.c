#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s32 f;
    u8 pad[8];
} Item;

typedef struct {
    s32 f_00;
    u32 f_04;
    s32 f_08;
    u32 f_0C;
    s32 f_10;
    Item items[32];
} Root;

extern Root lbl_803655F8;
__declspec(section ".data") extern M2C_UNK lbl_80219C0C;

void *memset(void *, int, u32);
void ARFree(void *);
void fn_801AB68C(void *);

void fn_801AD0B4(void) {
    Root *g = &lbl_803655F8;
    u32 sp8;
    s32 i;
    Item *p;
    s32 k;

    g->f_00 = g->f_00 - 1;
    if (g->f_00 == 0) {
        p = g->items;
        for (i = 0; i < 4; i++) {
            for (k = 0; k < 8; k++) {
                if (p->f == 1 && ((u32) p != 0)) {
                    p->f = 0;
                }
                p++;
            }
        }
        memset(g->items, 0, 0x180);
        if (!g->f_04) {
            ARFree(&sp8);
            if (sp8 != g->f_0C) {
                fn_801AB68C(&lbl_80219C0C);
            }
            g->f_08 = 0;
            g->f_0C = 0;
            g->f_10 = 0;
        }
    }
}
