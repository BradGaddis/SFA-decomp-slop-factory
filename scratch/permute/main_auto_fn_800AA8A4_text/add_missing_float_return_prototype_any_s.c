#include "types.h"

M2C_UNK fn_800A2CDC(M2C_UNK);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8024923C;
extern void *__restrict lbl_80386040;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern f32 lbl_80388EE4;
extern f32 lbl_80388EE8;

void fn_800AA8A4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    s32 sp48;
    f32 sp8;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u8 temp_r4;

    temp_f1 = M2C_BITWISE(f32, fn_80160D18(0U, lbl_80388E88, lbl_80388E88));
    if ((s32) arg0 == 0x1F67) {
        goto block_8;
    }
    if ((s32) arg0 >= 0x1F67) {
        goto block_6;
    }
    if ((s32) arg0 == 0x71C) {
        goto block_30;
    }
    if ((s32) arg0 >= 0x71C) {
        goto block_54;
    }
    if ((s32) arg0 == 0x25A) {
        goto block_38;
    }
    return;
block_6:
    if ((s32) arg0 == 0x1F95) {
        goto block_46;
    }
    return;
block_8:
    if ((s32) arg2 != 0) {
        goto block_16;
    }
    fn_8015D974(M2C_BITWISE(f32, fn_8015CD34(temp_f1)), M2C_ERROR(/* Read from unset register $f2 */));
    sp48 = 0x1F66;
    temp_r3 = M2C_FIELD(((u8 *)&lbl_8024923C + ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x8A) * 0xC)), u32 *, 4);
    if (temp_r3 == 0U) {
        goto block_14;
    }
    if ((u8) M2C_FIELD((temp_r3 + (M2C_FIELD(lbl_80386040, s32 *, 0xB8) * 4)), u8 *, -2) != 1) {
        goto block_12;
    }
    var_f1 = M2C_BITWISE(f32, fn_800C3D54(M2C_FIELD(lbl_80386040, u32 *, 0x50)));
    goto block_13;
block_12:
    var_f1 = lbl_80388E88;
block_13:
    sp8 = var_f1;
    goto block_15;
block_14:
    temp_ret = fn_801EFB1C(M2C_FIELD(lbl_80386040, f32 *, 0xA8), M2C_ERROR(/* Read from unset register $f2 */));
    sp8 = M2C_BITWISE(f32, fn_8015F068(((temp_ret % 30) << 0x10) / 30, 0x88888889U, M2C_BITWISE(f32, temp_ret)));
block_15:
    fn_801622C8(0x1F65U, 1U, (u32) &sp48, (u32) &sp8, 0U, 0U, lbl_80388E8C);
    fn_8015CD98();
block_16:
    if ((s32) arg2 == 1) {
        goto block_18;
    }
    if ((s32) arg2 != 2) {
        goto block_54;
    }
block_18:
    temp_r4 = M2C_FIELD(lbl_80386040, u8 *, 0x8B);
    if ((s32) temp_r4 != 8) {
        goto block_20;
    }
    if ((M2C_FIELD(lbl_80386040, f32 *, 0xAC) + M2C_FIELD(lbl_80386040, f32 *, 0xA8)) > lbl_80388EE4) {
        goto block_26;
    }
block_20:
    if ((s8) temp_r4 != 0xD) {
        goto block_22;
    }
    if ((u32) M2C_FIELD(lbl_80386040, u32 *, 0x120) >= 5U) {
        goto block_26;
    }
block_22:
    if ((s8) temp_r4 != 0x11) {
        goto block_24;
    }
    if ((u32) M2C_FIELD(lbl_80386040, u32 *, 0x120) >= 5U) {
        goto block_26;
    }
block_24:
    if ((s8) temp_r4 != 0x18) {
        goto block_54;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((M2C_FIELD(lbl_80386040, f32 *, 0xAC) + M2C_FIELD(lbl_80386040, f32 *, 0xA8)) != lbl_80388EE8) {
        goto block_54;
    }
block_26:
    fn_8015D974(M2C_BITWISE(f32, fn_8015CD34(M2C_ERROR(/* Read from unset register $f1 */))), M2C_ERROR(/* Read from unset register $f2 */));
    if ((s32) arg2 != 1) {
        goto block_28;
    }
    fn_80162108(0x1FA2U);
    goto block_29;
block_28:
    fn_800A2CDC(0x1FA2);
block_29:
    fn_8015CD98();
    return;
block_30:
    if ((s32) arg2 != 0) {
        goto block_54;
    }
    fn_8015D974(M2C_BITWISE(f32, fn_8015CD34(temp_f1)), M2C_ERROR(/* Read from unset register $f2 */));
    sp48 = 0x71B;
    temp_r3_2 = M2C_FIELD(((u8 *)&lbl_8024923C + ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x8A) * 0xC)), u32 *, 4);
    if (temp_r3_2 == 0U) {
        goto block_36;
    }
    if ((u8) M2C_FIELD((temp_r3_2 + (M2C_FIELD(lbl_80386040, s32 *, 0xB8) * 4)), u8 *, -2) != 2) {
        goto block_34;
    }
    var_f1_2 = M2C_BITWISE(f32, fn_800C3D54(M2C_FIELD(lbl_80386040, u32 *, 0x50)));
    goto block_35;
block_34:
    var_f1_2 = lbl_80388E88;
block_35:
    sp8 = var_f1_2;
    goto block_37;
block_36:
    temp_ret_2 = fn_801EFB1C(M2C_FIELD(lbl_80386040, f32 *, 0xA8), M2C_ERROR(/* Read from unset register $f2 */));
    sp8 = M2C_BITWISE(f32, fn_8015F068(((temp_ret_2 % 30) << 0x10) / 30, 0x88888889U, M2C_BITWISE(f32, temp_ret_2)));
block_37:
    fn_801622C8(0x71AU, 1U, (u32) &sp48, (u32) &sp8, 0U, 0U, lbl_80388E8C);
    fn_8015CD98();
    return;
block_38:
    if ((s32) arg2 != 0) {
        goto block_54;
    }
    fn_8015D974(M2C_BITWISE(f32, fn_8015CD34(temp_f1)), M2C_ERROR(/* Read from unset register $f2 */));
    sp48 = 0x259;
    temp_r3_3 = M2C_FIELD(((u8 *)&lbl_8024923C + ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x8A) * 0xC)), u32 *, 4);
    if (temp_r3_3 == 0U) {
        goto block_44;
    }
    if ((u8) M2C_FIELD((temp_r3_3 + (M2C_FIELD(lbl_80386040, s32 *, 0xB8) * 4)), u8 *, -2) != 3) {
        goto block_42;
    }
    var_f1_3 = M2C_BITWISE(f32, fn_800C3D54(M2C_FIELD(lbl_80386040, u32 *, 0x50)));
    goto block_43;
block_42:
    var_f1_3 = lbl_80388E88;
block_43:
    sp8 = var_f1_3;
    goto block_45;
block_44:
    temp_ret_3 = fn_801EFB1C(M2C_FIELD(lbl_80386040, f32 *, 0xA8), M2C_ERROR(/* Read from unset register $f2 */));
    sp8 = M2C_BITWISE(f32, fn_8015F068(((temp_ret_3 % 30) << 0x10) / 30, 0x88888889U, M2C_BITWISE(f32, temp_ret_3)));
block_45:
    fn_801622C8(0x258U, 1U, (u32) &sp48, (u32) &sp8, 0U, 0U, lbl_80388E8C);
    fn_8015CD98();
    return;
block_46:
    if ((s32) arg2 != 0) {
        goto block_54;
    }
    fn_8015D974(M2C_BITWISE(f32, fn_8015CD34(temp_f1)), M2C_ERROR(/* Read from unset register $f2 */));
    sp48 = 0x1F94;
    temp_r3_4 = M2C_FIELD(((u8 *)&lbl_8024923C + ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x8A) * 0xC)), u32 *, 4);
    if (temp_r3_4 == 0U) {
        goto block_52;
    }
    if ((u8) M2C_FIELD((temp_r3_4 + (M2C_FIELD(lbl_80386040, s32 *, 0xB8) * 4)), u8 *, -2) != 4) {
        goto block_50;
    }
    var_f1_4 = M2C_BITWISE(f32, fn_800C3D54(M2C_FIELD(lbl_80386040, u32 *, 0x50)));
    goto block_51;
block_50:
    var_f1_4 = lbl_80388E88;
block_51:
    sp8 = var_f1_4;
    goto block_53;
block_52:
    /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_4 = fn_801EFB1C(M2C_FIELD(lbl_80386040, f32 *, 0xA8), M2C_ERROR(/* Read from unset register $f2 */));
    sp8 = M2C_BITWISE(f32, fn_8015F068(((temp_ret_4 % 30) << 0x10) / 30, 0x88888889U, M2C_BITWISE(f32, temp_ret_4)));
block_53:
    fn_801622C8(0x1F93U, 1U, (u32) &sp48, (u32) &sp8, 0U, 0U, lbl_80388E8C);
    fn_8015CD98();
block_54:
    return;
}
