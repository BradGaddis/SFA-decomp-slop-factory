#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D74FC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK fn_800D6DF4();                              /* extern */
extern "C" M2C_UNK fn_800D6E60(M2C_UNK, M2C_UNK);                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80213C68;
extern "C" s32 lbl_803862C0;
extern "C" const f32 lbl_803894D0;

extern "C" void fn_800D8FF0(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_r0_2;
    s32 var_r6;
    u32 var_r5_2;
    u32 var_r5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 var_r0;
    u8 var_r3;
    u32 var_r5_3;
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;

    fn_800D6DF4();
    M2C_FIELD(arg0, void **, 0x10) = (void *) (lbl_803862C0 + (M2C_FIELD(arg2, s16 *, 0) * 0xF0));
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u16 *, 0xA) & 0xFF73);
    if ((u8) M2C_FIELD(arg2, u8 *, 3) == 0) {
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) | 0x10000);
    }
    var_r6 = 0;
    M2C_FIELD(arg0, s8 *, 0x45) = var_r6;
    M2C_FIELD(arg0, s8 *, 0x37) = var_r6;
    M2C_FIELD(arg0, s16 *, 0x22) = -1;
    fn_800D6E60(arg0 + 0x14, var_r6);
    M2C_FIELD(arg0, s8 *, 0x46) = 0;
    var_r5 = arg0;
    var_r6 = 0;
    M2C_FIELD(arg0, s8 *, 0x47) = 0;
    M2C_FIELD(arg0, u8 *, 0x44) = (u8) M2C_FIELD(arg2, u8 *, 2);
    while (var_r6 < (s32) M2C_FIELD(arg0, u8 *, 0x44)) {
        temp_r4 = M2C_FIELD(arg0, void **, 4);
        temp_r0 = M2C_FIELD(arg2, u8 *, var_r6 + 4);
        var_r6 += 1;
        M2C_FIELD(var_r5, s32 *, 0x38) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x1D8) + (M2C_FIELD(temp_r4, u16 *, 0x1D4) * temp_r0));
        var_r5 += 4;
    }
    fn_800D74FC(arg0 + 0x28, 0U, 0U, 0U);
    M2C_FIELD(arg0, s8 *, 0x50) = 0;
    M2C_FIELD(arg0, u8 *, 0x51) = 0U;
    M2C_FIELD(arg0, u8 *, 0x52) = 0U;
    M2C_FIELD(arg0, u8 *, 0x53) = 0U;
    M2C_FIELD(arg0, u8 *, 0x54) = 0U;
    M2C_FIELD(arg0, u8 *, 0x55) = 0U;
    M2C_FIELD(arg0, u8 *, 0x56) = 0U;
    M2C_FIELD(arg0, u8 *, 0x57) = 0U;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x44) == 0) {
        if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x77) == 0) {
            var_r5_2 = M2C_FIELD(&lbl_80213C68, u8 *, 0xB) + 8;
        } else {
            var_r5_2 = M2C_FIELD(&lbl_80213C68, u8 *, 0x17) + 8;
        }
    } else if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x77) == 0) {
        var_r5_2 = M2C_FIELD(&lbl_80213C68, u8 *, 0x23) + 8;
    } else {
        var_r5_2 = M2C_FIELD(&lbl_80213C68, u8 *, 0x2F) + 8;
    }
    M2C_FIELD(arg0, s8 *, 0x50) = var_r5_2;
    var_r0 = 0;
    var_r5_3 = var_r5_2 + 0xC;
    temp_r3 = M2C_FIELD(arg0, void **, 0x10);
    if ((M2C_FIELD(temp_r3, f32 *, 0x5C) != lbl_803894D0) || (M2C_FIELD(temp_r3, f32 *, 0x60) != lbl_803894D0)) {
        var_r0 = 1;
    }
    if (var_r0 != 0) {
        M2C_FIELD(arg0, u8 *, 0x51) = var_r5_3;
        var_r5_3 += 4;
    }
    if (((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x73) != 0) || (M2C_FIELD(arg0, s32 *, 0x1C) & 1)) {
        M2C_FIELD(arg0, u8 *, 0x52) = var_r5_3;
        var_r5_3 += 0xC;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u16 *, 0xA) & 0x40) {
        M2C_FIELD(arg0, u8 *, 0x53) = var_r5_3;
        var_r5_3 += 4;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x44);
    if (temp_r0_2 != 0) {
        M2C_FIELD(arg0, u8 *, 0x54) = var_r5_3;
        var_r5_3 += (temp_r0_2 * 8) & 0x7F8;
    }
    temp_r4_2 = M2C_FIELD(arg0, void **, 0x10);
    var_r3 = 0;
    if (((u8) M2C_FIELD(temp_r4_2, u8 *, 0x70) != 0) && (M2C_FIELD(temp_r4_2, f32 *, 0x6C) != lbl_803894D0)) {
        var_r3 = 1;
    }
    if (var_r3 != 0) {
        M2C_FIELD(arg0, u8 *, 0x55) = var_r5_3;
        var_r5_3 += 0xC;
        if ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x70) + 1) <= 2) {
            M2C_FIELD(arg0, u8 *, 0x56) = var_r5_3;
            var_r5_3 += 0x1C;
        }
    }
    M2C_FIELD(arg0, u8 *, 0x57) = var_r5_3;
    M2C_FIELD(arg0, u8 *, 0x35) = (u8) (var_r5_3 + 8);
    if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76) >= 2U) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0xF8 / (s32) M2C_FIELD(arg0, u8 *, 0x35);
    }
    M2C_FIELD(arg0, s8 *, 0x36) = (s8) var_r0_2;
}
