#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021C000;
__declspec(section ".data") extern M2C_UNK lbl_80298334;
__declspec(section ".data") extern M2C_UNK lbl_80381C88;

u32 fn_801E7B8C(u32 arg0, f32 farg0) {
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 *temp_r25;
    s32 *var_r26;
    s32 *var_r28;
    s32 var_r23;
    u32 *var_r24;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r29;
    u8 *var_r27;
    u8 *var_r25;
    u8 *var_r30;

    temp_r25 = (int *)(arg0 + 0x400);
    var_r26 = temp_r25 + 0x400;
    fn_801E865C(M2C_BITWISE(f32, fn_801E87E4((u32) ((u8 *)&lbl_80381C88 + 0x254), (u32) ((u8 *)&lbl_80381C88 + 0x154), (u32) ((u8 *)&lbl_80381C88 + 0x54))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_801E84F0(&lbl_80298334, (u8 *)&lbl_80381C88 + 0x24, &lbl_80381C88);
    temp_f29 = M2C_FIELD(&lbl_8021C000, f32 *, 0x14);
    temp_f30 = M2C_FIELD(&lbl_8021C000, f32 *, 0);
    var_r29 = arg0;
    temp_f23 = M2C_FIELD(&lbl_80381C88, f32 *, 0x10);
    var_r28 = temp_r25;
    temp_f20 = temp_f29;
    temp_f22 = M2C_FIELD(&lbl_80381C88, f32 *, 0x20);
    temp_f21 = temp_f30;
    temp_f26 = M2C_FIELD(&lbl_8021C000, f32 *, 4) * temp_f23;
    temp_f24 = M2C_FIELD(&lbl_80381C88, f32 *, 0);
    temp_f25 = M2C_FIELD(&lbl_8021C000, f32 *, 4) * temp_f22;
    var_r27 = (u8 *)&lbl_80381C88 + 0x154;
    temp_f28 = M2C_FIELD(&lbl_8021C000, f32 *, 0x10);
    temp_f31 = M2C_FIELD(&lbl_8021C000, f32 *, 0x18);
    var_r30 = (u8 *)&lbl_80381C88 + 0x254;
    var_r25 = (u8 *)&lbl_80381C88 + 0x54;
    var_r24 = (unsigned int *)(var_r26 + 0x400);
    var_r23 = 0;
    do {
        var_f1 = (temp_f24 * (f32) *var_r30) + temp_f28;
        if (var_f1 < temp_f29) {
            var_f1 = temp_f29;
        }
        if (var_f1 > temp_f30) {
            var_f1 = temp_f30;
        }
        temp_r3_2 = fn_801EFB1C(var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(var_r29, M2C_UNK *, 0) = (s32) (temp_r3_2 << 0x18);
        *var_r28 = temp_r3_2 << 8;
        var_f1_2 = temp_f31 + ((temp_f23 * (f32) *var_r27) - temp_f26);
        if (var_f1_2 < temp_f29) {
            var_f1_2 = temp_f29;
        }
        if (var_f1_2 > temp_f30) {
            var_f1_2 = temp_f30;
        }
        *var_r26 = fn_801EFB1C(var_f1_2, M2C_ERROR(/* Read from unset register $f2 */)) << 0x10;
        var_f1_3 = temp_f31 + ((temp_f22 * (f32) *var_r25) - temp_f25);
        if (var_f1_3 < temp_f20) {
            var_f1_3 = temp_f20;
        }
        if (var_f1_3 > temp_f21) {
            var_f1_3 = temp_f21;
        }
        /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_801EFB1C(var_f1_3, M2C_ERROR(/* Read from unset register $f2 */));
        var_r23 += 1;
        *var_r24 = temp_r3;
        var_r30 += 1;
        var_r29 += 4;
        var_r28 += 4;
        var_r27 += 1;
        var_r26 += 4;
        var_r25 += 1;
        var_r24 += 4;
    } while (var_r23 < 0x100);
    return temp_r3;
}
