#include "types.h"

M2C_UNK fn_8003CE84(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_8003CFD0(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_8017703C(f32, f32, f32, f32, f32, f32);  /* extern */
M2C_UNK fn_801775E4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385D48;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;
extern f32 lbl_80387550;
extern f32 lbl_80387554;

void fn_8003FB94(void *arg0) {
    u8 *var_r30;
    s32 var_r29;

    var_r30 = arg0;
    for (var_r29 = 0; var_r29 < (s32) lbl_80385D48; var_r29++) {
        fn_8003CE84(&lbl_802B2900, M2C_FIELD(var_r30, s32 *, 0x38));
        fn_8003CFD0(&lbl_802B2900, M2C_FIELD(var_r30, s32 *, 0x38));
        var_r30 += 4;
    }
    lbl_80385D48 = 0;
    fn_801775E4();
    fn_8017703C(lbl_80387544, lbl_80387544, lbl_80387550, lbl_80387554, lbl_80387544, lbl_80387540);
}
