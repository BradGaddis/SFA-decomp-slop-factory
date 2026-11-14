#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" const f32 lbl_80389F90;
extern "C" const f32 lbl_80389F94;
extern "C" f32 lbl_80389F98;
extern "C" f32 lbl_80389F9C;
extern "C" const f32 lbl_80389FA0;

extern "C" void fn_801076BC(void const *__restrict arg0) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r7;
    f32 *var_r7_2;
    f32 *var_r7_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;

    switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153)) { /* irregular */
    case 2:
        sp8 = lbl_80389F90;
        var_r7 = &sp8;
        spC = lbl_80389F90;
        *((s32 *) &sp10) = lbl_80389F94;
        sp14 = lbl_80389F98;
        sp18 = lbl_80389F94;
        sp1C = lbl_80389F90;
        sp20 = lbl_80389F94;
        sp24 = lbl_80389F98;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
            var_r7 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80389F90;
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389F90;
            M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80389F94;
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80389F98;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
            M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(var_r7, f32 *, 0);
            temp_f1 = M2C_FIELD(var_r7, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(var_r7, f32 *, 4);
            temp_f0 = M2C_FIELD(var_r7, f32 *, 0xC);
            var_r7 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x50) = temp_f1;
            if (M2C_FIELD(arg0, f32 *, 0x50)) M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(var_r7, f32 *, 0);
            temp_f1_2 = M2C_FIELD(var_r7, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(var_r7, f32 *, 4);
            temp_f0_2 = M2C_FIELD(var_r7, f32 *, 0xC);
            var_r7 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x60) = temp_f1_2;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f0_2;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(var_r7, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) M2C_FIELD(var_r7, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(var_r7, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(var_r7, f32 *, 0xC);
            return;
        }
        return;
    case 3:
        var_r7_2 = &sp8;
        sp8 = lbl_80389F90;
        spC = lbl_80389F90;
        sp10 = lbl_80389F94;
        sp14 = lbl_80389F9C;
        sp18 = lbl_80389F94;
        sp1C = lbl_80389F90;
        sp20 = lbl_80389F94;
        sp24 = lbl_80389F9C;
        sp28 = lbl_80389FA0;
        sp2C = lbl_80389F9C;
        sp30 = lbl_80389F94;
        sp34 = lbl_80389F9C;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
            var_r7_2 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80389F90;
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389F90;
            M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80389F94;
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80389F9C;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
            M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(var_r7_2, f32 *, 0);
            temp_f1_3 = M2C_FIELD(var_r7_2, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(var_r7_2, f32 *, 4);
            temp_f0_3 = M2C_FIELD(var_r7_2, f32 *, 0xC);
            var_r7_2 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x50) = temp_f1_3;
            M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_3;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(var_r7_2, f32 *, 0);
            temp_f1_4 = M2C_FIELD(var_r7_2, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(var_r7_2, f32 *, 4);
            temp_f0_4 = M2C_FIELD(var_r7_2, f32 *, 0xC);
            var_r7_2 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x60) = temp_f1_4;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f0_4;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(var_r7_2, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) M2C_FIELD(var_r7_2, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(var_r7_2, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(var_r7_2, f32 *, 0xC);
            return;
        }
        break;
    case 4:
        sp10 = lbl_80389F94;
        var_r7_3 = &sp8;
        sp8 = lbl_80389F90;
        spC = lbl_80389F90;
        sp14 = lbl_80389F9C;
        sp18 = lbl_80389F94;
        sp1C = lbl_80389F90;
        sp20 = lbl_80389F94;
        sp24 = lbl_80389F9C;
        sp28 = lbl_80389F90;
        sp2C = lbl_80389F9C;
        sp30 = lbl_80389F94;
        sp34 = lbl_80389F9C;
        sp38 = lbl_80389F94;
        sp3C = lbl_80389F9C;
        sp40 = lbl_80389F94;
        sp44 = lbl_80389F9C;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
            var_r7_3 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80389F90;
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389F90;
            M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80389F94;
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_80389F9C;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
            M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(var_r7_3, f32 *, 0);
            temp_f1_5 = M2C_FIELD(var_r7_3, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(var_r7_3, f32 *, 4);
            temp_f0_5 = M2C_FIELD(var_r7_3, f32 *, 0xC);
            var_r7_3 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x50) = temp_f1_5;
            M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_5;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(var_r7_3, f32 *, 0);
            temp_f1_6 = M2C_FIELD(var_r7_3, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(var_r7_3, f32 *, 4);
            temp_f0_6 = M2C_FIELD(var_r7_3, f32 *, 0xC);
            var_r7_3 += 0x10;
            M2C_FIELD(arg0, f32 *, 0x60) = temp_f1_6;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f0_6;
        }
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(var_r7_3, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) M2C_FIELD(var_r7_3, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(var_r7_3, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(var_r7_3, f32 *, 0xC);
        }
        break;
    }
}
