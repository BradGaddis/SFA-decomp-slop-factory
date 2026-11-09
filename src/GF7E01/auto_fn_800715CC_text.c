#include "types.h"

__declspec(section ".data") extern s32 lbl_8022A2D0[];
__declspec(section ".data") extern s32 lbl_802BD11C[];
__declspec(section ".data") extern s16 lbl_802BD134[];
extern s32 lbl_80385E48;
extern s32 lbl_80385E50;
extern s32 lbl_80385E54;
extern s32 lbl_80385E58;
extern s32 lbl_80385E5C;
extern s32 lbl_80385E60;
extern u32 lbl_80385E64;
extern u8 lbl_80386148;
extern void fn_80071544(void);
extern M2C_UNK fn_800C54D8();
extern M2C_UNK fn_8001A0C8();
extern M2C_UNK fn_800C53EC();
extern M2C_UNK fn_8001A884();

u32 fn_800715CC(s32 arg0) {
    s32 temp_r30;
    s32 temp_r5;
    s32 var_r31;
    s32 var_r3;

    if ((arg0 < 0) || (arg0 >= 0x20)) {
        return -1U;
    }
    if (lbl_80385E50 >= 6) {
        return -1U;
    }
    lbl_80385E5C = 0;
    if ((s8) lbl_80386148 != 0) {
        var_r31 = (fn_800C54D8() + 0x1F) & 0xFFFFFFE0;
    } else {
        var_r31 = (fn_8001A0C8(lbl_8022A2D0[arg0]) + 0x1F) & 0xFFFFFFE0;
    }
    temp_r5 = lbl_80385E58 - lbl_80385E54;
    if (var_r31 >= temp_r5) {
        lbl_80385E5C |= 0x80;
        return -1U;
    }
    lbl_80385E60 = 1;
    temp_r30 = lbl_80385E48 + lbl_80385E54;
    if ((s8) lbl_80386148 != 0) {
        var_r3 = fn_800C53EC(temp_r30, (s32) fn_80071544);
    } else {
        var_r3 = fn_8001A884(temp_r30, lbl_8022A2D0[arg0], temp_r5, (s32) fn_80071544);
    }
    lbl_80385E64 = (u32) var_r3;
    lbl_802BD11C[lbl_80385E50] = temp_r30;
    lbl_802BD134[lbl_80385E50] = (s16) arg0;
    lbl_80385E54 += var_r31;
    lbl_80385E50 += 1;
    return 0U;
}
