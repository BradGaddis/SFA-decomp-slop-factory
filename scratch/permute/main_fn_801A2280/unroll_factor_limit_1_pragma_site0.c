#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_80198204();                              /* extern */
__declspec(section ".data") extern f64 lbl_802173A0;
__declspec(section ".data") extern s32 lbl_8034AEB0;
__declspec(section ".data") extern u8 lbl_8034AEB4;
__declspec(section ".data") extern M2C_UNK lbl_80350B18;

u32 fn_801A2280(u32 arg0, f32 farg0) {
    u16 s0;
    s32 spC;
    s32 sp8;
    u8 *var_r27;
    s32 temp_r27;
    s32 var_r28;

    if ((s8) M2C_FIELD(arg0, u8 *, 0x72) == 0) {
        return 0U;
    }
    fn_801A54CC();
    fn_8019DBD0();
    if ((s32) M2C_FIELD(&lbl_80350B18, s32 *, 4) != 0) {
        fn_8019DBB0();
    } else {
        M2C_FIELD(&lbl_80350B18, s32 *, 4) = 1;
        fn_8019DBB0();
        fn_80198204();
        M2C_FIELD(&lbl_80350B18, s32 *, 4) = 2;
        var_r27 = &lbl_8034AEB4;
        var_r28 = 0;
        do {
            if ((s32) *var_r27 == 1) {
                fn_801A3A1C((u32) var_r27);
            }
            var_r28 += 1;
            var_r27 += 0xC0;
        } while (var_r28 < 0x10);
        M2C_FIELD(&lbl_80350B18, s32 *, 4) = 3;
        fn_801A558C();
        M2C_FIELD(&lbl_80350B18, s32 *, 4) = 0;
    }
    temp_r27 = M2C_FIELD(&lbl_80350B18, s32 *, 0);
    M2C_FIELD(&lbl_80350B18, s32 *, 0) = 0;
    fn_801A2934(arg0, (u32) &spC, (u32) &sp8, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(&lbl_80350B18, s32 *, 0) = temp_r27;
    M2C_FIELD(arg0, u32 *, 0x9C) = fn_801EFB1C((f32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48) * ((f32) spC / (f32) sp8), (f32) lbl_802173A0);
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) lbl_8034AEB0;
    return M2C_ERROR(/* Read from unset register $r3 */);
}
