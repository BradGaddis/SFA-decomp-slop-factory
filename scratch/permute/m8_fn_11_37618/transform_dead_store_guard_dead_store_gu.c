#include "types.h"

M2C_UNK fn_11_381A0(void *, M2C_UNK, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_14B0;
__declspec(section ".data") extern const f32 lbl_11_rodata_14B8;
__declspec(section ".data") extern f32 lbl_11_rodata_14C0;
__declspec(section ".data") extern f32 lbl_11_rodata_14C4;
__declspec(section ".data") extern f32 lbl_11_rodata_14E0;
__declspec(section ".data") extern f32 lbl_11_rodata_14E4;
__declspec(section ".data") extern f32 lbl_11_rodata_14E8;
__declspec(section ".data") extern const f32 lbl_11_rodata_14EC;
extern f32 lbl_80385B08;

void fn_11_37618(u8 *arg0) {
    f32 temp_f1;
    s16 temp_r0;
    s32 var_r5;
    u8 *var_r6;
    u8 *var_r7;
    u8 *var_r8;
    u32 b0;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x110);
    if (temp_f1 < lbl_11_rodata_14B0) {
        M2C_FIELD(arg0, f32 *, 0x108) = temp_f1;
        if (M2C_FIELD(arg0, f32 *, 0x108) < lbl_11_rodata_14C0) {
            M2C_FIELD(arg0, f32 *, 0x108) = (f32) lbl_11_rodata_14C0;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x108) = (f32) lbl_11_rodata_14B0;
    }
    if (M2C_FIELD(arg0, f32 *, 0x110) > lbl_11_rodata_14E0) {
        fn_11_381A0(arg0, 1, &lbl_11_rodata_14E8, &lbl_11_rodata_14E4, &lbl_11_rodata_14B0, &lbl_11_rodata_14C4, lbl_11_rodata_14C4, lbl_11_rodata_14B0, lbl_11_rodata_14E4, lbl_11_rodata_14E8);
    }
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x118) == lbl_11_rodata_14EC) {
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_11_rodata_14C0;
        fn_8009145C(0x3AU, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_14B8, lbl_11_rodata_14C0);
    }
    var_r6 = arg0;
    var_r7 = arg0;
    var_r8 = arg0;
    var_r5 = 0;
loop_10:
    if (var_r5 < (s16) M2C_FIELD(arg0, s16 *, 0x126)) {
        var_r5 += 1;
        M2C_FIELD(var_r6, f32 *, 0x268) = (f32) -((M2C_FIELD(arg0, f32 *, 0x11C) * lbl_80385B08) - M2C_FIELD(var_r6, f32 *, 0x268));
        M2C_FIELD(var_r7, f32 *, 0x148) = (f32) (M2C_FIELD(var_r7, f32 *, 0x148) + (M2C_FIELD(var_r6, f32 *, 0x264) * lbl_80385B08));
        M2C_FIELD(var_r7, f32 *, 0x14C) = (f32) (M2C_FIELD(var_r7, f32 *, 0x14C) + (M2C_FIELD(var_r6, f32 *, 0x268) * lbl_80385B08));
        if (M2C_FIELD(var_r7, f32 *, 0x14C)) M2C_FIELD(var_r7, f32 *, 0x150) = (f32) (M2C_FIELD(var_r7, f32 *, 0x150) + (M2C_FIELD(var_r6, f32 *, 0x26C) * lbl_80385B08));
        M2C_FIELD(var_r6, f32 *, 0x264) = (f32) (M2C_FIELD(var_r6, f32 *, 0x264) + (M2C_FIELD(var_r6, f32 *, 0x2F4) * lbl_80385B08));
        M2C_FIELD(var_r6, f32 *, 0x268) = (f32) (M2C_FIELD(var_r6, f32 *, 0x268) + (M2C_FIELD(var_r6, f32 *, 0x2F8) * lbl_80385B08));
        M2C_FIELD(var_r6, f32 *, 0x26C) = (f32) (M2C_FIELD(var_r6, f32 *, 0x26C) + (M2C_FIELD(var_r6, f32 *, 0x2FC) * lbl_80385B08));
        var_r6 += 0xC;
        M2C_FIELD(var_r7, s16 *, 0x154) = (s16) (M2C_FIELD(var_r7, s16 *, 0x154) + M2C_FIELD(var_r8, s16 *, 0x384));
        M2C_FIELD(var_r7, s16 *, 0x156) = (s16) (M2C_FIELD(var_r7, s16 *, 0x156) + M2C_FIELD(var_r8, s16 *, 0x386));
        temp_r0 = M2C_FIELD(var_r8, s16 *, 0x388);
        var_r8 += 6;
        M2C_FIELD(var_r7, s16 *, 0x158) = (s16) (M2C_FIELD(var_r7, s16 *, 0x158) + temp_r0);
        var_r7 += 0x18;
        goto loop_10;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_11_rodata_14C0) {
        M2C_FIELD(arg0, s16 *, 0x100) = (s16) (M2C_FIELD(arg0, s16 *, 0x100) + 1);
    }
}
