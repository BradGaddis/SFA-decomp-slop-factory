#include "types.h"

void fn_800D335C(void *, void *, u32, u32, u32, u32, u32, u32, f32);
void fn_800E9D24(void *, void *, s32, s32);
s32 fn_80060A38(void *, void *, s32, s32, s32, f32);

extern s32 lbl_80386170;
extern u32 *lbl_80386220;
extern u8 lbl_802D2AA8[];
extern f32 lbl_803897A0;
extern const f32 lbl_803897B8;
extern f32 lbl_803897DC;
extern f32 lbl_803897E0;

void fn_800EB088(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 *g;
    u8 *q;
    u8 ok;
    u8 ok2;
    u8 bits;
    s32 i;
    s32 v;
    u8 sp8[8];

    if (arg3 == 0) {
        fn_800D335C(sp8, &lbl_80386170, 0, 0x1C0, 0, 0, 0, 1, lbl_803897A0);
        ok = 0;
        q = (u8 *)M2C_FIELD(&lbl_80386170, u32 *, 0);
        if ((q != 0) && (*(u32 *)q == M2C_FIELD(&lbl_80386170, u32 *, 4))) {
            ok = 1;
        }
        if (ok) {
            ok2 = 0;
            q = (u8 *)M2C_FIELD(&lbl_80386170, u32 *, 0);
            if ((q != 0) && (*(u32 *)q == M2C_FIELD(&lbl_80386170, u32 *, 4))) {
                ok2 = 1;
            }
            q = ok2 ? q : 0;
            fn_800E9D24(q, arg0, arg1, arg2);
        }
    } else {
        g = lbl_80386220;
        ok = 0;
        if ((g != 0) && (*g == M2C_FIELD(&lbl_80386220, u32 *, 4))) {
            ok = 1;
        }
        if (ok) {
            ok2 = 0;
            if ((g != 0) && (*g == M2C_FIELD(&lbl_80386220, u32 *, 4))) {
                ok2 = 1;
            }
            if (ok2) {
            } else {
                g = 0;
            }
            if ((arg1 < 0) || (arg1 >= 4)) {
                arg1 = 4;
            }
            if ((arg2 < 0) || (arg2 >= 4)) {
                arg2 = 4;
            }
            if (arg1 == arg2) {
                return;
            }
            bits = 0;
            for (i = 0; i < 4; i++) {
                if (i == arg1) {
                    if (fn_80060A38(lbl_802D2AA8 + (i * 0xC), arg0, 0, 0, 0x11FF, lbl_803897E0) == 0) {
                        bits = bits | (1 << i);
                    }
                }
            }
            if (bits == 0) {
                return;
            }
            v = M2C_FIELD(g, s32 *, 0x360);
            M2C_FIELD(g, s32 *, 0x360) = (v == 0) ? 9 : (v - 1);
            q = (u8 *)g + 0x40 + (M2C_FIELD(g, s32 *, 0x360) * 0x50);
            *(f32 *)(q + 4) = lbl_803897B8;
            *(u8 *)(q + 0x14) = bits;
            if (arg0 != 0) {
                *(f32 *)(q + 8) = *(f32 *)((u8 *)arg0 + 0);
                *(f32 *)(q + 0xC) = *(f32 *)((u8 *)arg0 + 4);
                *(f32 *)(q + 0x10) = *(f32 *)((u8 *)arg0 + 8);
            }
            *(u8 *)(q + 0x15) = arg2;
            *(u8 *)(q + 0x16) = arg3;
            v = *(s8 *)(q + 0x16);
            switch (v) {
            case 0:
                *(f32 *)q = lbl_803897DC;
                break;
            case 1:
            case 2:
            case 3:
                *(f32 *)q = lbl_803897DC;
                break;
            }
        }
    }
}
