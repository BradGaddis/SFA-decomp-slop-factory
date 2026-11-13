#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001A598(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80133BFC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);

extern "C" u32 sp40;

M2C_UNK fn_80133BFC(void *, u32);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029DFC0;

extern "C" u32 fn_8001AB7C(u32 arg0) {
    u8 *temp_r31;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_r6;
    void *__restrict temp_r30;
    M2C_UNK sp8;
    u8 *temp_r3;
    void *__restrict temp_r3_2;
    u8 *temp_r5;
    void *__restrict temp_r5_2;
    u8 *var_r7;

  temp_r31 = (unsigned char *)(*(temp_r5 + (arg0 * 4)));
     temp_r5 = (u8 *)&lbl_8029DFC0 + 0x300;
    temp_r30 = M2C_FIELD(temp_r31, void **, 0x38);
    fn_8001A598(arg0, (u32) &sp8, (u32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */));
    if (sp40 != 3) {
        return 0U;
    }
    M2C_FIELD(temp_r31, u32 *, 0x3C) = fn_8015FFD4(M2C_FIELD(temp_r30, s32 *, 0x20));
    fn_80133BFC(temp_r30, M2C_FIELD(temp_r31, u32 *, 0x3C));
    temp_r5_2 = (u8 *)&lbl_8029DFC0 + 0x480;
    var_r7 = (u8 *)&lbl_8029DFC0 + 0x260;
    M2C_FIELD(&lbl_8029DFC0, s32 *, 0x480) = (s32) M2C_FIELD(temp_r31, s32 *, 0x78);
    var_r6 = 0;
    M2C_FIELD(temp_r5_2, s32 *, 4) = (s32) M2C_FIELD(temp_r31, s32 *, 0x7C);
    M2C_FIELD(temp_r5_2, s32 *, 8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x80);
    M2C_FIELD(temp_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x84);
    M2C_FIELD(temp_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(temp_r31, s32 *, 0x88);
    M2C_FIELD(temp_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(temp_r31, s32 *, 0x8C);
    M2C_FIELD(temp_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(temp_r31, s32 *, 0x90);
    var_ctr = 0xA;
loop_3:
    if ((u32) M2C_FIELD(var_r7, u32 *, 4) == 0U) {
        temp_r6 = var_r6 * 0x10;
        temp_r3 = (u8 *)&lbl_8029DFC0 + 0x260;
        *(temp_r3 + temp_r6) = (unsigned char)(temp_r31 + 0x55);
        temp_r3_2 = temp_r3 + temp_r6;
        M2C_FIELD(temp_r3_2, void **, 4) = temp_r30;
        M2C_FIELD(temp_r3_2, u32 *, 8) = (u32) M2C_FIELD(temp_r31, u32 *, 0x3C);
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x48);
    } else {
        var_r7 += 0x10;
        var_r6 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_3;
        }
    }
    M2C_FIELD(temp_r30, M2C_UNK (**)(), 0x34)();
    M2C_FIELD(temp_r31, s8 *, 0x54) = -0xA;
    return 0U;
}
