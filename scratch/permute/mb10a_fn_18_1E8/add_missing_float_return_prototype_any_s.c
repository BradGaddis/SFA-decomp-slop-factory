#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3B74C();
extern s32 fn_11_3BD3C();
extern void fn_18_3E8();
extern void fn_8002010C(u32 a, u32 b, s32 c);
__declspec(section ".data") extern M2C_UNK lbl_18_bss_0;
__declspec(section ".data") extern const f32 lbl_18_rodata_70;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern u8 lbl_80385C90;

typedef struct Blk {
    u8 pad0[4];
    s32 off4;
    s32 off8;
} Blk;

void fn_18_1E8(void * arg0) {
    void *self = arg0;
    f32 var_f0;
    f32 t;
    u32 temp_r3;
    u32 temp_ret;
    s32 var_r5;
    Blk *b;
    u8 *ent;
    u8 *base = (u8 *) &lbl_18_bss_0;

    if (*(u16 *) ((u8 *) &lbl_802A2B60 + 0x14A) & 0x100) {
        if (*(u16 *) ((u8 *) self + 8) != 0) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        }
    } else if (*(u16 *) ((u8 *) self + 8) == 0) {
        var_r5 = 3;
        if ((s32) lbl_80385C90 <= 3) {
            var_r5 = lbl_80385C90;
        }
        b = (Blk *) *(u8 **) (base + 0x260);
        ent = (u8 *) b + b->off4 + var_r5 * 0x24;
        *(void **) (base + 0x264) = ent;
        *(void **) (base + 0x268) = (u8 *) b + b->off8 + var_r5 * 0x14;
        var_f0 = lbl_18_rodata_70;
        t = *(f32 *) (ent + 8);
        var_f0 = (var_f0 > t) ? var_f0 : t;
        *(f32 *) (ent + 8) = var_f0;
        var_f0 = lbl_18_rodata_70;
        t = *(f32 *) (*(u8 **) (base + 0x264) + 0xC);
        var_f0 = (var_f0 > t) ? var_f0 : t;
        *(f32 *) (*(u8 **) (base + 0x264) + 0xC) = var_f0;
        var_f0 = lbl_18_rodata_70;
        t = *(f32 *) (*(u8 **) (base + 0x264) + 0x18);
        var_f0 = (var_f0 > t) ? var_f0 : t;
        *(f32 *) (*(u8 **) (base + 0x264) + 0x18) = var_f0;
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x160);
        temp_r3 = temp_ret;
        if (temp_r3 != 0) {
            fn_8002010C(temp_r3, 1U, 0);
            *(s32 *) (temp_r3 + 0xA8) = 0;
            *(f32 *) (temp_r3 + 0x88) = lbl_18_rodata_74;
            *(f32 *) (temp_r3 + 0x84) = lbl_18_rodata_74;
            *(f32 *) (temp_r3 + 0x80) = lbl_18_rodata_74;
            *(s32 *) (temp_r3 + 0x98) = 0;
            *(s32 *) (temp_r3 + 0x94) = 0;
            *(s32 *) (temp_r3 + 0x90) = 0;
            *(s8 *) (temp_r3 + 0xAC) = 2;
            *(s8 *) (temp_r3 + 0xD4) = 0;
            *(f32 *) (temp_r3 + 0xD0) = lbl_18_rodata_74;
            *(f32 *) (temp_r3 + 0xCC) = lbl_18_rodata_74;
            *(f32 *) (temp_r3 + 0xC8) = lbl_18_rodata_74;
            *(s8 *) (temp_r3 + 0xD5) = 0;
            *(void **) (temp_r3 + 0x20) = (void *) &fn_18_3E8;
            *(s32 *) (temp_r3 + 0x24) = 0;
            *(s32 *) (temp_r3 + 0x2C) = 0;
            *(s32 *) (temp_r3 + 0x28) = 0;
            *(u16 *) (temp_r3 + 6) = *(u16 *) (temp_r3 + 6) & 0xFFFE;
        }
    }
    if (fn_11_3BD3C(self, *(s32 *) ((u8 *) self + 0x38)) < 0) {
        fn_11_3B74C(self, *(s32 *) ((u8 *) self + 0x38));
        fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        fn_8003CFD0((u32) ((u8 *) &lbl_802B2900), (u32) self);
    }
}
