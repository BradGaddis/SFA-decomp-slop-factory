#include "types.h"

extern f32 fn_8018D25C();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80201870;
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029BC68;
extern u32 lbl_80385198;
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern u32 lbl_80385C08;
extern s32 lbl_80385C0C;
extern s32 lbl_80385C10;
extern s32 lbl_80385C14;
extern s32 lbl_80385C18;
extern s32 lbl_80385C1C;
extern s32 lbl_80385C28;
extern void *lbl_80385C2C;
extern u8 lbl_80385C30;

s32 fn_8001957C(void) {
    M2C_UNK *var_r4;
    f32 var_f1;
    s16 temp_r3;
    s32 *var_r4_2;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r5;
    u32 temp_r30;
    u32 temp_ret;

    if ((s8) lbl_80385C30 == 0) {
        lbl_80385C2C = (u8 *)&lbl_80201870 + 0x81B0;
        lbl_80385C30 = 1;
    }
    lbl_80385C28 = 0;
    fn_801776B8();
    fn_8001747C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r30 = strlen((s32) lbl_80385198, (s32) (u32) (u64) fn_8018A25C(0xB00000U, lbl_80385198));
    fn_801776B8();
    temp_r3 = fn_8018A740(fn_8001747C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    switch (temp_r3) {                              /* irregular */
    case 0:
        fn_8018A688(0);
        M2C_FIELD(&lbl_802995E0, s8 *, 0x1F) = 1;
        break;
    default:
    case 5:
        fn_8018A688(4);
        M2C_FIELD(&lbl_802995E0, s8 *, 0x1F) = 0;
        break;
    }
    var_f1 = fn_8018D25C();
    var_r4 = &lbl_8029BC68;
  var_ctr = 3;
     var_r5 = 0;
    do {
        M2C_FIELD(var_r4, s32 *, 0) = 0;
        var_r5 += 0x18;
        M2C_FIELD(var_r4, s32 *, 4) = 0;
        M2C_FIELD(var_r4, s32 *, 8) = 0;
        M2C_FIELD(var_r4, s32 *, 0xC) = 0;
        M2C_FIELD(var_r4, s32 *, 0x10) = 0;
        M2C_FIELD(var_r4, s32 *, 0x14) = 0;
        M2C_FIELD(var_r4, s32 *, 0x18) = 0;
        M2C_FIELD(var_r4, s32 *, 0x1C) = 0;
        M2C_FIELD(var_r4, s32 *, 0x20) = 0;
        M2C_FIELD(var_r4, s32 *, 0x24) = 0;
        M2C_FIELD(var_r4, s32 *, 0x28) = 0;
        M2C_FIELD(var_r4, s32 *, 0x2C) = 0;
        M2C_FIELD(var_r4, s32 *, 0x30) = 0;
        M2C_FIELD(var_r4, s32 *, 0x34) = 0;
        M2C_FIELD(var_r4, s32 *, 0x38) = 0;
        M2C_FIELD(var_r4, s32 *, 0x3C) = 0;
        M2C_FIELD(var_r4, s32 *, 0x40) = 0;
        M2C_FIELD(var_r4, s32 *, 0x44) = 0;
        M2C_FIELD(var_r4, s32 *, 0x48) = 0;
        M2C_FIELD(var_r4, s32 *, 0x4C) = 0;
        M2C_FIELD(var_r4, s32 *, 0x50) = 0;
        M2C_FIELD(var_r4, s32 *, 0x54) = 0;
        M2C_FIELD(var_r4, s32 *, 0x58) = 0;
        M2C_FIELD(var_r4, s32 *, 0x5C) = 0;
        var_r4 += 0x60;
        var_ctr -= 1;
    } while (var_ctr != 0);
    var_r4_2 = (int *) ((u8 *)&lbl_8029BC68 + (var_r5 * 4));
    var_ctr_2 = 0x4D - var_r5;
    if (var_r5 < 0x4D) {
        do {
            *var_r4_2 = 0;
            var_r4_2 += 4;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
    lbl_80385C14 = 0;
    lbl_80385C0C = 0x28000;
    if ((u32) lbl_80385B74 != 0U) {
        if ((s32) (lbl_80385B7C - lbl_80385B78) >= 0x28000) {
            lbl_80385C08 = lbl_80385B74 + lbl_80385B78;
            lbl_80385B78 += 0x28000;
        } else {
            goto block_15;
        }
    } else {
block_15:
        /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8015FFD4(0x28000);
        var_f1 = (*( f32 *)(void *)&(temp_ret));
        lbl_80385C08 = temp_ret;
    }
    lbl_80385C10 = 0;
    lbl_80385C1C = 0;
    lbl_80385C18 = 0;
    fn_8018D930(2U, (u32) (u64) fn_8001747C(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_8018E62C(0, 0x8000, 0x20000, 1, ((s32)0));
    fn_8018E62C(1, 0x8000, 0x20000, 1, ((s32)0));
    fn_8018E62C(2, 0x8000, 0x20000, 1, ((s32)0));
    fn_8018E670();
    return 0;
}
