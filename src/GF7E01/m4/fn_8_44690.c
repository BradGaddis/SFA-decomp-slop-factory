#include "types.h"
typedef struct Src { u8 pad0[8]; u8 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; } Src;
typedef struct Dst { u32 f0; s32 f4; u8 f8; u8 pad9[3]; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; } Dst;
extern M2C_UNK lbl_8_data_128C;
extern M2C_UNK lbl_8_data_1334;
extern M2C_UNK lbl_8_data_1D68;
extern void *fn_8_4AB4(u32);
extern void fn_8_3B7D8(void *, void *, void *);
extern void fn_8_4AFDC(void *, s32, s32, void *, u8 *);
void *fn_8_44690(Src *a) {
    u8 sp10[8];
    u8 sp8[8];
    Dst *p = fn_8_4AB4(0x28);
    if (p != 0) {
        s32 n, m;
        u8 *inner = (u8*)p + 0x1C;
        *(void**)p = &lbl_8_data_1334;
        *(void**)p = &lbl_8_data_128C;
        p->f4 = 0;
        *(void**)p = &lbl_8_data_1D68;
        p->f8 = a->f8;
        p->fC = a->fC;
        p->f10 = a->f10;
        p->f14 = a->f14;
        p->f18 = a->f18;
        p->f20 = a->f20;
        fn_8_3B7D8(sp10, inner, p);
        n = a->f24;
        m = n + a->f1C;
        sp8[0] = sp8[4];
        fn_8_4AFDC(inner, n, m, sp10, sp8);
    }
    return p;
}
