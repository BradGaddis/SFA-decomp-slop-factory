#include "types.h"

extern const f32 lbl_12_rodata_234[];
extern const f32 lbl_12_rodata_240[];
extern const f32 lbl_12_rodata_244[];
extern const f32 lbl_12_rodata_290[];
extern const f32 lbl_12_rodata_310[];
extern u32 lbl_802B2900[];
extern f32 lbl_80385B08[];

extern u32 fn_80122B14(u32);
extern void fn_80125BDC(u32);
extern void fn_8003CE84(u32, u32);
extern void fn_8003CFD0(u32, u32);
extern void fn_8009145C(s32, u32, s32, s32, f32, f32);
extern void fn_800D335C(s32, s32, s32, s32, u32, s32, s32, s32, f32);

void fn_12_6C1C(u8 *arg0) {
    s32 sp8;
    f32 v310;
    f32 v234;
    s32 count;
    u8 *cursor;
    u8 *t4;
    u8 *t5;

    t4 = *(u8 **)(arg0 + 0x1F0);
    if ((t4 != NULL) && (*(u32 *)(arg0 + 0x1F4) != *(u32 *)t4)) {
        *(u8 **)(arg0 + 0x1F0) = NULL;
    }
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x100) {
        t5 = *(u8 **)(arg0 + 0x1F0);
        if (t5 != NULL) {
            v234 = lbl_12_rodata_234[0];
            cursor = t5 + 0x38;
            v310 = lbl_12_rodata_310[0];
            count = 0;
            while (count < (s8) *(u8 *)(*(u8 **)(arg0 + 0x1F0) + 0x290)) {
                fn_80125BDC((u32) cursor);
                if (*(f32 *) (cursor + 0x30) <= v234) {
                    *(f32 *) (cursor + 0x3C) = (f32) (*(f32 *)(cursor + 0x3C) + lbl_80385B08[0]);
                }
                if (*(f32 *) (cursor + 0x3C) > v310) {
                    *(f32 *) (cursor + 0x3C) = lbl_12_rodata_234[0];
                    *(f32 *) (cursor + 0x30) = *(f32 *)(cursor + 0x38);
                }
                count += 1;
                cursor += 0x48;
            }
        }
    }
    if ((fn_80122B14((u32) arg0) != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) &&
        ((s32) M2C_FIELD(arg0, s32 *, 0xA8) == 0x169F) && (M2C_FIELD(arg0, u16 *, 0x100) & 0x800)) {
        *(f32 *) (arg0 + 0x180) = (f32) (lbl_12_rodata_290[0] * lbl_80385B08[0] + *(f32 *)(arg0 + 0x180));
    }
    M2C_FIELD(arg0, u16 *, 6) &= ~2;
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        if (M2C_FIELD(arg0, u16 *, 0x100) & 0x2000) {
            fn_8009145C(0x47, (u32) (arg0 + 0x80), 0, 0, *(f32 *) lbl_12_rodata_240, lbl_12_rodata_234[0]);
            fn_800D335C((u32) &sp8, 0, 0, 0x225, (u32) arg0 + 0x80, 0, 0, 1, lbl_12_rodata_244[0]);
            M2C_FIELD(arg0, u16 *, 0x100) &= ~0x2000;
            return;
        }
        if (M2C_FIELD(arg0, u16 *, 8) != 0) {
            fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
        }
        fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    }
}
