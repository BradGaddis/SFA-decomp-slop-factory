#include "types.h"

M2C_UNK fn_80011C68(void *, s32, void *);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
extern u8 *lbl_80385190;
extern s32 lbl_80385194;
extern s32 lbl_80385B14;
extern s32 lbl_80385C00;
extern const f32 lbl_80386D50;
extern const f32 lbl_80386D58;
extern f32 lbl_80386D5C;
extern f32 lbl_80386D60;
extern const f32 lbl_80386D64;
extern const f32 lbl_80386D6C;
extern const f32 lbl_80386D80;
extern const f64 lbl_80386D88;

u32 fn_800182F0(u32 arg0, u32 arg1) {
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 var_f3;
    s16 temp_r0;
    s32 temp_r3;
    u8 *temp_r29;
    u8 *temp_r30;

    if ((arg1 >= 0) && ((s32) arg1 < 8)) {
        lbl_80385190 = (u8 *)&lbl_8029B2F0 + (arg1 * 0xBC);
    }
    M2C_FIELD(lbl_80385190, s16 *, 0x12) = 4;
    temp_r29 = lbl_80385190;
    M2C_FIELD(lbl_80385190, s16 *, 0xC) = 0;
    M2C_FIELD(lbl_80385190, s16 *, 0xE) = 0;
    M2C_FIELD(lbl_80385190, s16 *, 0x10) = 0;
    fn_80011C68(lbl_80385190 + 0x5C, arg0 + 0x50, lbl_80385190);
    fn_800147C0();
    fn_800135E8((s32) (temp_r29 + 0x2C), (s32) (temp_r29 + 0xC), (s32) M2C_FIELD(temp_r29, s16 *, 0x12), (s32) temp_r29);
    M2C_FIELD(temp_r29, s16 *, 0x14) = (s16) (lbl_80386D80 * M2C_FIELD(arg0, f32 *, 0x3C));
    M2C_FIELD(temp_r29, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 0x34);
    M2C_FIELD(temp_r29, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 0x38);
    M2C_FIELD(temp_r29, f32 *, 0x24) = (f32) ((lbl_80386D58 * M2C_FIELD(arg0, f32 *, 0x34)) + M2C_FIELD(arg0, f32 *, 0x2C));
    M2C_FIELD(temp_r29, f32 *, 0x28) = (f32) ((lbl_80386D58 * M2C_FIELD(arg0, f32 *, 0x38)) + M2C_FIELD(arg0, f32 *, 0x30));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x34);
    if (temp_f1 > lbl_80386D64) {
        M2C_FIELD(temp_r29, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) / temp_f1);
    } else {
        M2C_FIELD(temp_r29, f32 *, 0x20) = (f32) lbl_80386D5C;
    }
    temp_f31 = fn_8015F068((s16) M2C_FIELD(temp_r29, s16 *, 0x14) >> 1);
    temp_f1_2 = fn_8015EFD0((s16) M2C_FIELD(temp_r29, s16 *, 0x14) >> 1);
    if (fabs(temp_f31) > (f32) lbl_80386D88) {
        var_f3 = (lbl_80386D60 * temp_f1_2) / temp_f31;
        M2C_FIELD(temp_r29, f32 *, 0x8C) = var_f3;
    } else {
        var_f3 = lbl_80386D5C;
        M2C_FIELD(temp_r29, f32 *, 0x8C) = var_f3;
    }
    if (fabs(var_f3) > (f32) lbl_80386D88) {
        M2C_FIELD(temp_r29, f32 *, 0x90) = __fres(var_f3);
    } else {
        M2C_FIELD(temp_r29, f32 *, 0x90) = (f32) lbl_80386D5C;
    }
    temp_f2 = fabs(temp_f31);
    M2C_FIELD(temp_r29, f32 *, 0x94) = temp_f31;
    M2C_FIELD(temp_r29, f32 *, 0x98) = temp_f1_2;
    if (temp_f2 > (f32) lbl_80386D88) {
        M2C_FIELD(temp_r29, f32 *, 0x9C) = __fres(temp_f31);
    } else {
        M2C_FIELD(temp_r29, f32 *, 0x9C) = (f32) lbl_80386D5C;
    }
    if (fabs(temp_f1_2) > (f32) lbl_80386D88) {
        M2C_FIELD(temp_r29, f32 *, 0xA0) = __fres(temp_f1_2);
    } else {
        M2C_FIELD(temp_r29, f32 *, 0xA0) = (f32) lbl_80386D5C;
    }
    temp_r30 = lbl_80385190;
    temp_f31_2 = fn_8015F068((s16) M2C_FIELD(temp_r30, s16 *, 0x14) >> 1);
    if (!((lbl_80386D50 * (lbl_80386D6C * (f32) fn_8015F1BC(temp_f31_2 * M2C_FIELD(temp_r30, f32 *, 0x20), fn_8015EFD0((s16) M2C_FIELD(temp_r30, s16 *, 0x14) >> 1)))) <= lbl_80386D64)) {
        fn_8013B160((u32) &sp8);
        fn_8015B61C((u32) (temp_r30 + 0xA4), (u32) (s32) M2C_FIELD(temp_r30, f32 *, 0x18));
        fn_80162620(1, (s32) M2C_FIELD(temp_r30, f32 *, 0x24), temp_r30 + 0xA4);
    }
    M2C_FIELD(lbl_80385190, s16 *, 0xB8) = (s16) arg1;
    M2C_FIELD(lbl_80385190, s16 *, 0xBA) = (s16) arg1;
    if (((s32) arg1 >= 0) && ((s32) arg1 < 4)) {
        temp_r0 = M2C_FIELD(temp_r29, s16 *, 0x14);
        if ((temp_r0 > 1) && (temp_r0 < 0x7FFF)) {
            fn_80018068(arg1);
        }
    }
    lbl_80385C00 = lbl_80385B14;
    temp_r3 = fn_8003FC38();
    lbl_80385194 = temp_r3;
    return (u32) temp_r3;
}
