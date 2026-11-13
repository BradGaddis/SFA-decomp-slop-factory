#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3C238();
s32 fn_11_3D880(s32, M2C_UNK);                      /* extern */
s16 fn_11_3D8E0(s32);                               /* extern */
M2C_UNK fn_11_ABDC(u32);                            /* extern */
extern void fn_11_A75C();
extern void fn_11_B1DC();
extern void fn_11_B3CC();
extern void fn_11_B640();
extern void fn_11_B9FC();
__declspec(section ".data") extern M2C_UNK lbl_11_data_4D0;
__declspec(section ".data") extern const f32 lbl_11_rodata_918;
__declspec(section ".data") extern const f32 lbl_11_rodata_91C;
__declspec(section ".data") extern const f32 lbl_11_rodata_920;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;

void fn_11_A4F8(u32 arg0, void * __restrict arg1, f32 farg0, f32 farg1) {
    void *self = arg1;
    u16 s0;
    M2C_UNK *var_r28;
    f32 temp_f1;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3;
    u32 temp_ret;
    u8 *temp_r29;
    u32 var_r27;
    u32 b0;

    fn_8002010C(arg0, 4U, farg0, farg1);
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    M2C_FIELD(arg0, s32 *, 0xA8) = fn_11_3D880(M2C_FIELD(arg0, s32 *, 0x100), 0);
    M2C_FIELD(arg0, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(arg0, s32 *, 0x100));
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_11_A75C);
    M2C_FIELD(arg0, M2C_UNK **, 0x2C) = (int *) (&fn_11_B1DC);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_918;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0);
    temp_f1 = M2C_FIELD(self, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_11_rodata_91C;
    fn_11_3C238(arg0, M2C_FIELD(arg0, s32 *, 0x100), temp_f1);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) < 0x32) {
        M2C_FIELD(arg0, s16 *, 0xE0) = 0x2710;
        M2C_FIELD(arg0, s16 *, 0xDE) = (s16) M2C_FIELD(arg0, s16 *, 0xE0);
    }
    var_r27 = 0U;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xCC) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
    var_r28 = &lbl_11_data_4D0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xCE) = (s16) M2C_FIELD(arg0, s16 *, 0xE0);
    do {
        temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x170U);
        temp_r3 = temp_ret;
        if (temp_r3 != 0) {
            temp_r29 = M2C_FIELD(temp_r3, void **, 0x10);
            fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
            temp_r3_2 = M2C_FIELD(var_r28, s32 *, 0x28);
            if ((temp_r3_2 >= 0) != 0) {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_2, temp_r3, 0U, temp_r3 + 0x40, 0x19FFU);
            }
            M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x160) = &lbl_11_data_4D0;
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(var_r28, s32 *, 0xC);
            M2C_FIELD(temp_r3, s16 *, 0xF4) = (s16) M2C_FIELD(temp_r29, s16 *, 0xF4);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_B640);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_11_B9FC);
            temp_r3_3 = M2C_FIELD(var_r28, s32 *, 0x20);
            if (temp_r3_3 < (s32) M2C_FIELD(temp_r29, s32 *, 0x12C)) {
                M2C_FIELD(temp_r29, s32 *, 0x12C) = temp_r3_3;
            }
            if ((s32) M2C_FIELD(var_r28, s32 *, 0x20) < 0) {
                fn_11_3C238(temp_r3, M2C_FIELD(temp_r29, s32 *, 0x100));
            } else {
                M2C_FIELD(temp_r3, s16 *, 0xE0) = 0x2710;
                M2C_FIELD(temp_r3, s16 *, 0xDE) = (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
                M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = NULL;
            }
            M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_B3CC);
            M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_11_rodata_920;
            M2C_FIELD(temp_r3, u32 *, 0x100) = var_r27;
            M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) lbl_11_rodata_918;
            fn_8015E874(temp_r3 + 0x80, temp_r29 + 0x80, var_r28);
            M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(var_r28, f32 *, 0x10);
            M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(var_r28, f32 *, 0x14);
            M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(var_r28, f32 *, 0x18);
        }
        var_r27 += 1;
        var_r28 += 0x30;
    } while (var_r27 < 0x1DU);
    fn_11_ABDC(arg0);
}
