#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2F30;
__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
extern u32 lbl_80385D84;
extern s32 lbl_80385D88;
extern u32 lbl_80385D8C;
extern f32 lbl_80385D90;
extern s16 lbl_80385D98;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB4;

u32 fn_80063F9C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f4;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r0;
    s16 var_r0;
    s16 var_r0_2;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r0_3;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r9;

    var_f1 = farg0;
    lbl_80385D84 = -1U;
    var_f31 = lbl_80387DB4;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1U;
    if ((arg0 >= 0) && ((s32) arg0 < 0x200) && ((temp_r9 = (u8 *)&lbl_802B3A70 + (arg0 * 0x24), ((arg4 == 0) != 0)) || ((u32) M2C_FIELD(temp_r9, u32 *, 0xC) != arg4))) {
        temp_r3 = M2C_FIELD(temp_r9, s16 *, 0x1A) & arg5;
        if (!(temp_r3 & 0x3000) && (temp_r3 & 0xFFF)) {
            var_f1 = M2C_BITWISE(f32, fn_80064278((u32) M2C_FIELD(temp_r9, s16 *, 0x18), M2C_FIELD(temp_r9, u32 *, 4), M2C_FIELD(temp_r9, u32 *, 8), arg1, arg2, var_f1, farg1, farg2, farg3, ((s32)0)));
            var_f31 = var_f1;
        }
    }
    ((s32)0);
    if (var_f31 == lbl_80387DA4) {
        lbl_80385D84 = arg0;
    }
    if (arg3 != 0) {
        M2C_FIELD(arg3, s16 *, 0) = (s16) lbl_80385D84;
        M2C_FIELD(arg3, s16 *, 4) = (s16) lbl_80385D88;
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4 = lbl_80385D84 * 0x24, (((u32) *((u8 *)&lbl_802B3A70 + temp_r4) == 0U) != 0))) {
            var_r0 = -1;
        } else {
            var_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4), s16 *, 0x20);
        }
        M2C_FIELD(arg3, s16 *, 2) = var_r0;
        if (((s32) lbl_80385D84 < 0) || (a = (s32) lbl_80385D84;   /* once, before the first call that uses it */ >= 0x200)) {
            var_r0_2 = lbl_80385D98;
        } else {
            temp_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + (lbl_80385D84 * 0x24)), s16 *, 0x18);
            if ((temp_r0 < 0) || (temp_r0 >= 0x2D0)) {
                var_r0_2 = lbl_80385D98;
            } else {
                temp_r5 = (void *) (*((u8 *)&lbl_802B2F30 + (temp_r0 * 4)));
                if (temp_r5 == NULL) {
                    var_r0_2 = lbl_80385D98;
                } else if (((s32) lbl_80385D88 < 0) || ((s32) lbl_80385D88 >= (s16) M2C_FIELD(temp_r5, s16 *, 0x20))) {
                    var_r0_2 = lbl_80385D98;
                } else {
                    var_r0_2 = (s16) (s8) *(M2C_FIELD(temp_r5, u8 ***, 0x50) + ((lbl_80385D88 * 0x10) + 8));
                }
            }
        }
        M2C_FIELD(arg3, s16 *, 6) = var_r0_2;
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r5_2 = (u8 *)&lbl_802B3A70 + (lbl_80385D84 * 0x24), (((u32) M2C_FIELD(temp_r5_2, u32 *, 0) == 0U) != 0))) {
            M2C_FIELD(arg3, f32 *, 8) = (f32) lbl_80387DA4;
            M2C_FIELD(arg3, f32 *, 0xC) = (f32) lbl_80387DA0;
            M2C_FIELD(arg3, f32 *, 0x10) = (f32) lbl_80387DA4;
        } else {
            fn_800672D8((u32) M2C_FIELD(temp_r5_2, s16 *, 0x18), M2C_FIELD(temp_r5_2, u32 *, 4), M2C_FIELD(temp_r5_2, u32 *, 8), (u32) lbl_80385D88, arg3 + 8, lbl_80385D8C, arg1 + 0x24, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        ((s32)0);
        if (var_f31 == lbl_80387DA4) {
            temp_f4 = lbl_80385D90 - var_f31;
            M2C_FIELD(arg3, f32 *, 0x14) = (f32) -((temp_f4 * M2C_FIELD(arg3, f32 *, 8)) - M2C_FIELD(arg1, f32 *, 0x24));
            M2C_FIELD(arg3, f32 *, 0x18) = (f32) -((temp_f4 * M2C_FIELD(arg3, f32 *, 0xC)) - M2C_FIELD(arg1, f32 *, 0x28));
            M2C_FIELD(arg3, f32 *, 0x1C) = (f32) -((temp_f4 * M2C_FIELD(arg3, f32 *, 0x10)) - M2C_FIELD(arg1, f32 *, 0x2C));
        }
        M2C_FIELD(arg3, f32 *, 0x2C) = var_f31;
        fn_80066F38(arg3 + 0x20, (s32) lbl_80385D84);
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_2 = lbl_80385D84 * 0x24, (((u32) *((u8 *)&lbl_802B3A70 + temp_r4_2) == 0U) != 0))) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4_2), s32 *, 0xC);
        }
        M2C_FIELD(arg3, s32 *, 0x30) = var_r0_3;
    }
    return M2C_BITWISE(u32, var_f31);
}
