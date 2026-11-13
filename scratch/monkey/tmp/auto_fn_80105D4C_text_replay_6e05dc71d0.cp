#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016388(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80106134(M2C_UNK);
extern "C" M2C_UNK fn_801066A0(M2C_UNK);
extern "C" M2C_UNK fn_80106A28(M2C_UNK);
extern "C" M2C_UNK fn_8015D1C4();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" const f32 lbl_80389F70;

extern "C" u32 fn_80105D4C(u32 arg0) {
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_cr0_gt;
    u16 var_r30;
    u16 var_r4;
    u32 temp_r3;
    u32 var_r3;
    u8 temp_r0;

    var_r3 = arg0;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 5U) {
        goto block_51;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 8U) {
        goto block_3;
    }
    return var_r3;
block_3:
    if (lbl_80389F70 == M2C_FIELD(var_r3, f32 *, 0x1C4)) {
        goto block_51;
    }
    fn_80016560(6U, 1U, -1U);
    fn_8015D1C4();
    fn_801066A0(var_r3);
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x1C0) != (s32) M2C_FIELD(var_r3, s32 *, 0xEC)) {
        goto block_8;
    }
    M2C_FIELD(var_r3, s32 *, 0x1C0) = 0;
    M2C_FIELD(var_r3, f32 *, 0x1D0) = (f32) lbl_80389F70;
    M2C_FIELD(var_r3, f32 *, 0x1CC) = (f32) lbl_80389F70;
    if ((s8) M2C_FIELD(var_r3, u8 *, 0x22D) == 0) {
        goto block_7;
    }
    M2C_FIELD(var_r3, s8 *, 0x22C) = 1;
block_7:
    M2C_FIELD(var_r3, s8 *, 0x22E) = 0;
    M2C_FIELD(var_r3, s32 *, 0x230) = 0;
    temp_r3 = fn_80106A28((s32) var_r3);
    M2C_FIELD(var_r3, f32 *, 0x80) = (f32) M2C_FIELD(var_r3, f32 *, 0x100);
    M2C_FIELD(var_r3, f32 *, 0x84) = (f32) M2C_FIELD(var_r3, f32 *, 0x104);
    M2C_FIELD(var_r3, f32 *, 0x88) = (f32) M2C_FIELD(var_r3, f32 *, 0x108);
    return temp_r3;
block_8:
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x288) != 1) {
        goto block_10;
    }
    fn_80106134(var_r3);
    goto block_50;
block_10:
    if (lbl_80389F70 != M2C_FIELD(var_r3, f32 *, 0x28C)) {
        goto block_12;
    }
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x28B) == 0) {
        goto block_49;
    }
block_12:
    var_r30 = (u16) M2C_FIELD(var_r3, s32 *, 0x98);
    if ((s32) var_r30 <= 0x8000) {
        goto block_14;
    }
    var_r30 += 0xFFFF0000;
block_14:
    fn_80106134(var_r3);
    temp_r0 = M2C_FIELD(var_r3, u8 *, 0x28B);
    if ((s32) temp_r0 == 2) {
        goto block_47;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_19;
    }
    if ((s32) temp_r0 == 0) {
        goto block_22;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_34;
    }
    goto block_22;
block_19:
    if ((s32) temp_r0 == 4) {
        goto block_21;
    }
    goto block_22;
block_21:
    var_r30 = (u16) M2C_FIELD(var_r3, s32 *, 0x98);
    goto block_48;
block_22:
    if ((s32) var_r30 == 0) {
        goto block_48;
    }
    temp_f3 = M2C_FIELD(var_r3, f32 *, 0x28C);
    if (!(temp_f3 > lbl_80389F70)) {
        goto block_29;
    }
    if ((s32) var_r30 >= 0) {
        goto block_27;
    }
    var_r30 = (u16) (s32) ((f32) var_r30 + temp_f3);
    if ((s32) var_r30 <= 0) {
        goto block_48;
    }
    M2C_FIELD(var_r3, f32 *, 0x28C) = (f32) lbl_80389F70;
    var_r30 = (u16) (s32) lbl_80389F70;
    goto block_48;
block_27:
    var_r30 = (u16) (s32) ((f32) var_r30 + temp_f3);
    if ((s32) var_r30 <= 0x8000) {
        goto block_48;
    }
    var_r30 += 0xFFFF0000;
    goto block_48;
block_29:
    if ((s32) var_r30 <= 0) {
        goto block_32;
    }
    var_r30 = (u16) (s32) ((f32) var_r30 + temp_f3);
    if ((s32) var_r30 >= 0) {
        goto block_48;
    }
    M2C_FIELD(var_r3, f32 *, 0x28C) = (f32) lbl_80389F70;
    var_r30 = (u16) (s32) lbl_80389F70;
    goto block_48;
block_32:
    var_r30 = (u16) (s32) ((f32) var_r30 + temp_f3);
    if ((s32) var_r30 >= -0x8000) {
        goto block_48;
    }
    var_r30 *= -1;
    goto block_48;
block_34:
    temp_f2 = M2C_FIELD(var_r3, f32 *, 0x28C);
    var_r4 = (u16) (s32) M2C_FIELD(var_r3, f32 *, 0x290);
    if (!(temp_f2 > lbl_80389F70)) {
        goto block_40;
    }
    temp_cr0_gt = (s32) var_r30 > 0x8000;
    var_r30 = (u16) (s32) ((f32) var_r30 + temp_f2);
    if (temp_cr0_gt == 0) {
        goto block_38;
    }
    if ((s32) var_r4 >= 0x8000) {
        goto block_38;
    }
    var_r4 += 0x10000;
block_38:
    if ((s32) var_r30 < (s32) var_r4) {
        goto block_48;
    }
    var_r30 = var_r4;
    goto block_48;
block_40:
    var_r30 = (u16) (s32) ((f32) var_r30 + temp_f2);
    if (var_r30 != 0) {
        goto block_42;
    }
    var_r30 += 0x10000;
    goto block_45;
block_42:
    if ((s32) var_r30 >= 0x8000) {
        goto block_45;
    }
    if ((s32) var_r4 < 0x8000) {
        goto block_45;
    }
    var_r30 += 0x10000;
block_45:
    if ((s32) var_r30 > (s32) var_r4) {
        goto block_48;
    }
    var_r30 = var_r4;
    goto block_48;
block_47:
    var_r30 = (u16) (s32) ((f32) var_r30 + M2C_FIELD(var_r3, f32 *, 0x28C));
block_48:
    M2C_FIELD(var_r3, s32 *, 0x98) = (s32) var_r30;
    goto block_50;
block_49:
    fn_80106134(var_r3);
block_50:
    M2C_FIELD(var_r3, s32 *, 0x1BC) = (s32) M2C_FIELD(var_r3, s32 *, 0x1C0);
    var_r3 = fn_80016388(6U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
block_51:
    return var_r3;
}
