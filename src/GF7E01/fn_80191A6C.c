#include "types.h"

extern s32 fn_80135648(void);
extern void fn_801918BC(void *);
extern s32 lbl_80386B40;
__declspec(section ".data") extern u8 lbl_80333EE8[];

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wC;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1C;
    u32 w20;
    u32 w24;
    u8  pad28[0x18];
    s16 v0;
    s16 pad0;
    s16 v1;
    s16 pad1;
    s16 v2;
    s16 pad2;
    s16 v3;
    s16 pad3;
    s16 v4;
    s16 pad4;
    s16 v5;
    s16 pad5;
    s16 v6;
    s16 pad6;
    s16 v7;
    s16 pad7;
    s16 v8;
    s16 pad8;
    s16 v9;
    s16 pad9;
} Entry;

void fn_80191A6C(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        Entry *p = (Entry *) lbl_80333EE8 + i;
        p->w4 = 0x50000000;
        p->w8 = 0;
        p->wC = -0x3C0;
        p->w10 = -0x3C0;
        p->w1C = 0;
        p->w20 = 0;
        p->w14 = 0x40;
        p->w18 = 0x7F;
        p->w24 = 0;
        p->v9 = 0;
        p->v8 = 0;
        p->v7 = 0;
        p->v6 = 0;
        p->v5 = 0;
        p->v4 = 0;
        p->v3 = 0;
        p->v2 = 0;
        p->v1 = 0;
        p->v0 = 0;
        fn_801918BC(p);
    }
    lbl_80386B40 = fn_80135648();
}
