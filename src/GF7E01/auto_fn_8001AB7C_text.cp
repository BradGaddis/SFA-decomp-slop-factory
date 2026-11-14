#include "types.h"

typedef struct Ent {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
} Ent;

typedef struct Row7 {
    u32 f[7];
} Row7;

extern "C" u8 lbl_8029DFC0[];

extern "C" void fn_8001A598(u32, void *, void *);
extern "C" u32 fn_8015FFD4(u32);
extern "C" void fn_80133BFC(void *, u32);

extern "C" u32 fn_8001AB7C(u32 arg0) {
    u8 sp8[0x48];
    u8 *base;
    u32 *tbl;
    u8 *r31;
    u8 *r30;
    s32 i;

    base = lbl_8029DFC0;
    tbl = (u32 *)(base + 0x300);
    r31 = (u8 *)tbl[arg0];
    r30 = *(u8 **)(r31 + 0x38);
    fn_8001A598(arg0, sp8, tbl);
    if (*(s16 *)(sp8 + 0x38) != 3) {
        return 0;
    }
    *(u32 *)(r31 + 0x3C) = fn_8015FFD4(*(u32 *)(r30 + 0x20));
    fn_80133BFC(r30, *(u32 *)(r31 + 0x3C));
    {
        Row7 *dst = (Row7 *)(base + 0x480);
        *dst = *(Row7 *)(r31 + 0x78);
    }
    for (i = 0; i < 10; i++) {
        if (((Ent *)(base + 0x260))[i].f4 == 0) {
            Ent *e2 = (Ent *)(base + 0x260);
            e2[i].f0 = (u32)(r31 + 0x55);
            e2[i].f4 = (u32)r30;
            e2[i].f8 = *(u32 *)(r31 + 0x3C);
            e2[i].fC = *(u32 *)(r31 + 0x48);
            break;
        }
    }
    (*(void (**)(void))(r30 + 0x34))();
    *(s8 *)(r31 + 0x54) = -0xA;
    return 0;
}
