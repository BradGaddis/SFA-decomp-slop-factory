#include "types.h"

extern M2C_UNK fn_11_38D38();
M2C_UNK fn_11_3B74C(void *, u32);                   /* extern */
s32 fn_11_3BD3C(void *, u32);                       /* extern */
M2C_UNK fn_11_3C7F8(u32, void *);                   /* extern */
s32 fn_11_3C89C(f32 *);                             /* extern */
M2C_UNK fn_11_3C948(u32, void *, M2C_UNK *, M2C_UNK *); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_770;
__declspec(section ".data") extern f32 lbl_11_rodata_778;
__declspec(section ".data") extern f32 lbl_11_rodata_77C;
__declspec(section ".data") extern f32 lbl_11_rodata_780;
__declspec(section ".data") extern f32 lbl_11_rodata_784;
__declspec(section ".data") extern f32 lbl_11_rodata_788;
__declspec(section ".data") extern f32 lbl_11_rodata_78C;
__declspec(section ".data") extern f32 lbl_11_rodata_790;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_620C(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    M2C_UNK sp18;
    f32 sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_ret;
    s32 var_r30;
    u16 temp_r29;
    u32 *var_r27;
    u32 *var_r28;
    u32 *var_r4;
    void *temp_r4;
    u32 *var_r4_2;

    u8 *sp14;
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 != 2) {
        if (temp_r0 < 2) {
            if (temp_r0) {
                if ((0 > temp_r0) != 0) {

                } else {
                    if ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x188) == NULL) {
                        var_r28 = NULL;
                    } else {
                        var_r28 = NULL;
                        temp_r29 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u16 *, 8);
                        var_r30 = 0;
                        var_r27 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u32 **, 0x18);
                        var_f31 = lbl_11_rodata_778;
loop_17:
                        if (var_r30 < (s32) temp_r29) {
                            if (((u32) (M2C_FIELD(var_r27, u32 *, 0) + 0x10000) != -1U) && (M2C_FIELD(var_r27, u8 *, 5) & 8) && !(M2C_FIELD(var_r27, f32 *, 0x84) < M2C_FIELD(self, f32 *, 0x84))) {
                                fn_8015E8A8(&sp18, var_r27 + 0x80, self + 0x80);
                                temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                                if (var_f31 > temp_f1) {
                                    var_f31 = temp_f1;
                                    var_r28 = var_r27;
                                }
                                fn_8003C9F8(var_r27);
                                var_r27 = ((s32)0);
                            }
                            var_r30 += 1;
                            goto loop_17;
                        }
                    }
                    M2C_FIELD(self, u32 **, 0x130) = var_r28;
                    if (var_r28 != NULL) {
                        M2C_FIELD(self, u32 *, 0x134) = (u32) *var_r28;
                    }
                    var_r4 = M2C_FIELD(self, u32 **, 0x130);
                    if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(self, u32 *, 0x134))) {

                    } else {
                        var_r4 = NULL;
                    }
                    if (var_r4 != NULL) {
                        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
                    }
                }
            } else {
                fn_11_3C7F8(M2C_FIELD(self, u32 *, 0x144), self + 0xE0);
                M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            }
        }
    } else {
        var_r4_2 = M2C_FIELD(self, u32 **, 0x130);
        if ((var_r4_2 != NULL) && ((u32) *var_r4_2 == (u32) M2C_FIELD(self, u32 *, 0x134))) {

        } else {
            var_r4_2 = NULL;
        }
        if (var_r4_2 != NULL) {
            M2C_FIELD(self, f32 *, 0xE0) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x80);
            M2C_FIELD(self, f32 *, 0xE4) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x84);
            M2C_FIELD(self, f32 *, 0xE8) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x88);
        } else {
            M2C_FIELD(self, s32 *, 0x34) = 0;
        }
    }
    M2C_FIELD(self, f32 *, 0x140) = (f32) (M2C_FIELD(self, f32 *, 0x140) - lbl_80385B08);
    var_f1 = M2C_FIELD(self, f32 *, 0x140);
    if (var_f1 < lbl_11_rodata_770) {
        M2C_FIELD(self, f32 *, 0x140) = (f32) ((f32) fn_80020344(0x64, 0xC8) / lbl_11_rodata_77C);
        if ((u32) M2C_FIELD(self, u32 *, 0x144) == 0U) {
            M2C_FIELD(self, s32 *, 0x110) = (s32) (fn_800203E4(0x100) + 0x200);
            var_f1 = (f32) fn_80020344(0x64, 0x12C);
            M2C_FIELD(self, f32 *, 0xF4) = (f32) (var_f1 / lbl_11_rodata_780);
        } else {
            temp_f1_2 = fn_11_38D38(6U);
            ((s32)0);
            if (temp_f1_2 == lbl_11_rodata_770) {
                M2C_FIELD(self, f32 *, 0xF4) = (f32) ((f32) fn_80020344(0x64, 0x12C) / lbl_11_rodata_780);
            } else {
                M2C_FIELD(self, f32 *, 0xF4) = (f32) (temp_f1_2 - ((f32) fn_80020344(0, 0x64) / lbl_11_rodata_780));
            }
            temp_f1_3 = fn_11_38D38(M2C_FIELD(self, u32 *, 0x144), 9);
            ((s32)0);
            if (temp_f1_3 == lbl_11_rodata_770) {
                /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret = fn_800203E4(0x100);
                var_f1 = M2C_BITWISE(f32, temp_ret);
                M2C_FIELD(self, s32 *, 0x110) = (s32) (temp_ret + 0x200);
            } else {
                var_f1 = (f32) fn_800203E4(0x100);
                M2C_FIELD(self, s32 *, 0x110) = (s32) (((lbl_11_rodata_784 * temp_f1_3 * lbl_80385B08) / lbl_11_rodata_788) - var_f1);
            }
        }
    }
    temp_r4 = self + 0xE0;
    fn_800208FC((u32) self, (u32) temp_r4, (u32) temp_r4, (u32) &sp10, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (((s32) M2C_FIELD((u32) self, s32 *, 0x34) == 2) && ((sp10 > (float)(u32) lbl_11_rodata_78C) || ((u32) sp14 < lbl_11_rodata_790))) {
        M2C_FIELD(self, s32 *, 0x34) = 0;
    }
    if ((u32) M2C_FIELD(self, u32 *, 0x144) != 0U) {
        sp24 = M2C_FIELD(self, f32 *, 0x80);
        sp28 = M2C_FIELD(self, f32 *, 0x84);
        sp2C = M2C_FIELD(self, f32 *, 0x88);
        if (fn_11_3C89C(&sp24) < 0) {
            if ((s32) M2C_FIELD(self, s32 *, 0x34) == 3) {
                M2C_FIELD(self, s32 *, 0x34) = 0;
            }
        } else {
            M2C_FIELD(self, s32 *, 0x34) = 3;
            fn_11_3C948(M2C_FIELD(self, u32 *, 0x144), self + 0xE0, &sp8, &spC);
            M2C_FIELD(self, f32 *, 0xE4) = sp28;
        }
    }
    if (fn_11_3BD3C(self, M2C_FIELD(self, u32 *, 0x144)) < 0) {
        fn_11_3B74C(self, M2C_FIELD(self, u32 *, 0x144));
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    }
}
