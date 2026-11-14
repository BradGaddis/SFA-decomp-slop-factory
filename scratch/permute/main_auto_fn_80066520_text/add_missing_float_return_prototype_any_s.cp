#pragma ppc_unroll_factor_limit 1
#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016388(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8006673C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
extern "C" M2C_UNK fn_80066F38(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80067098(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern "C" s16 lbl_80385D80;
extern "C" s32 lbl_80385D88;
extern "C" f32 lbl_80385D94;
extern "C" s16 lbl_80385D98;
extern "C" f32 lbl_80387DA4;
extern "C" f32 lbl_80387DDC;

void fn_80016560(u32, u32, s32);
f32 fn_8006673C(s32, u32, u32, u32, u32, f32);
void fn_80067098(s32, s32, void *);
void fn_80066F38(void *, s32);
void fn_80016388(u32, u32);

extern "C" f32 fn_80066520(u32 arg0, u8 *arg1, u32 arg2, u32 arg3) {
    f32 var_f1;
    u8 *base;
    s16 *var_r26;
    f32 var_f31;
    s32 temp_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    s32 var_r30;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 var_r0_3;
    s32 var_r25;
    s32 var_r29;
    s32 var_r0;
    s32 var_r0_2;
    void *temp_r4_2;
    base = (u8 *)&lbl_802B2CD0;

    fn_80016560(3U, 1U, -0x800);
    var_f31 = lbl_80387DDC;
    var_r26 = (short *)(base + 0x55A0);
    var_r30 = -1;
    var_r29 = -1;
    var_r25 = 0;
    while (var_r25 < (s16) lbl_80385D80) {
        /* add `extern f32 fn_8006673C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_f1 = fn_8006673C((u32) *var_r26, arg0, 0U, arg2, arg3, (f32)(var_f31) );
        if (var_f1 > var_f31) {
            var_f31 = var_f1;
            var_r30 = *var_r26;
            var_r29 = lbl_80385D88;
        }
        var_r26 += 1;
        var_r25 += 1;
    }
    if (0 > var_r30) {
        var_f31 = lbl_80385D94;
    }
    if (arg1 != NULL) {
        M2C_FIELD(arg1, s16 *, 0) = var_r30;
        M2C_FIELD(arg1, s16 *, 4) = var_r29;
        temp_r4 = var_r30 * 0x24;
        temp_r3 = base + 0xDA0;
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (*(u32 *)(temp_r3 + temp_r4) == 0U)) {
            var_r0 = -1;
        } else {
            var_r0 = M2C_FIELD((temp_r3 + temp_r4), s16 *, 0x20);
        }
        M2C_FIELD(arg1, s16 *, 2) = var_r0;
        if ((var_r30 < 0) || (var_r30 >= 0x200)) {
            *((s32 *) &var_r0_2) = lbl_80385D98;
        } else {
            temp_r0 = M2C_FIELD((base + 0xDA0 + (var_r30 * 0x24)), s16 *, 0x18);
            if ((temp_r0 < 0) || (temp_r0 >= 0x2D0)) {
                *((s32 *) &var_r0_2) = lbl_80385D98;
            } else {
                temp_r4_2 = *(void **)(base + 0x260 + (temp_r0 * 4));
                if (temp_r4_2 == NULL) {
                    *((s32 *) &var_r0_2) = lbl_80385D98;
                } else if ((var_r29 < 0) || (var_r29 >= (s16) M2C_FIELD(temp_r4_2, s16 *, 0x20))) {
                    var_r0_2 = lbl_80385D98;
                } else {
                    var_r0_2 = M2C_FIELD(M2C_FIELD(temp_r4_2, u8 **, 0x50) + ((var_r29 * 0x10) + 8), s8 *, 0);
                }
            }
        }
        M2C_FIELD(arg1, s16 *, 6) = var_r0_2;
        fn_80067098((s32) var_r30, (s32) var_r29, arg1 + 8);
        M2C_FIELD(arg1, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(arg1, f32 *, 0x18) = var_f31;
        M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 8);
        M2C_FIELD(arg1, f32 *, 0x2C) = (f32) lbl_80387DA4;
        fn_80066F38(arg1 + 0x20, (s32) var_r30);
        temp_r4_3 = var_r30 * 0x24;
        temp_r3_2 = base + 0xDA0;
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (*(u32 *)(temp_r3_2 + temp_r4_3) == 0U)) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = M2C_FIELD((temp_r3_2 + temp_r4_3), s32 *, 0xC);
        }
        M2C_FIELD(arg1, s32 *, 0x30) = var_r0_3;
    }
    fn_80016388(3U, 1U);
    return var_f31;
}
