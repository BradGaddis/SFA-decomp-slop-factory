#include "types.h"

s32 fn_8001CDA4(M2C_UNK *, M2C_UNK *, f32);         /* extern */
M2C_UNK fn_8008D478(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802BD060;
__declspec(section ".data") extern M2C_UNK lbl_802BD080;
__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
extern s32 lbl_80385B14;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern s16 lbl_80385E2C;
extern s16 lbl_80385E2E;

void fn_80072930(f32 farg0) {
    u16 s0;
    M2C_UNK sp2C;
    M2C_UNK sp20;
    M2C_UNK sp10;
    f32 temp_f1;
    s16 var_r0;
    s32 temp_r0;

    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    fn_80177900(0x80000001U);
    temp_r0 = lbl_80385B14 * 4;
    temp_f1 = *((u8 *)&lbl_802BD060 + temp_r0);
    lbl_80385DD4 = temp_f1;
    lbl_80385DD8 = *((u8 *)&lbl_802BD080 + temp_r0);
    if (fn_8001CDA4(&lbl_802BD080, &lbl_802BD060, temp_f1) != 0) {
        var_r0 = lbl_80385E2E;
    } else {
        var_r0 = *((u8 *)&lbl_802BD0A0 + (lbl_80385B14 * 2));
    }
    lbl_80385E2C = var_r0;
    fn_8008D478(&sp2C, &sp20, &sp10);
    fn_80019C50(&sp10);
    fn_80019808(0U, (u32) &sp20, (u32) &sp2C);
    fn_80019898();
    fn_80019898();
    fn_80019898();
}
