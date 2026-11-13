#include "types.h"

M2C_UNK fn_80011CCC(M2C_UNK *, s32, f32);           /* extern */
M2C_UNK fn_8015D214(M2C_UNK *);                     /* extern */
extern const f32 lbl_80388970;
extern const f32 lbl_80388974;
extern const f32 lbl_80388978;
extern f64 lbl_80388980;

u32 fn_8009D058(u32 arg0) {
    M2C_UNK sp10;
    f32 temp_f1;
    f32 var_f30;
    f64 var_f2;
    s16 temp_r3;
    s32 temp_r0;
    u32 temp_ret;
    u32 saved_reg_r31;
    u32 var_r3;
    u32 var_r30;

    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 var_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x2C) = (s32) saved_reg_r29;
    fn_80070C78(arg0 + 0xC0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
  temp_ret = fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */));
   temp_f1 = M2C_BITWISE(f32, temp_ret);
    var_r3 = temp_ret;
    if (temp_f1 > lbl_80388970) {
        temp_r3 = M2C_FIELD(arg0, s16 *, 0x13E);
        temp_r0 = ((u32) temp_r3 >> 0xEU) & 3;
        switch (temp_r0) {                          /* irregular */
        case 1:
            var_f2 = lbl_80388980;
            var_r30 = 0x1454;
            var_r29 = 0x1455;
            var_f30 = (f32) (temp_r3 & ~0xFFFFC000) * __fres(lbl_80388974);
            break;
        case 2:
            var_r30 = 0x1456;
            var_r29 = 0x1455;
            var_f2 = (f64) (f32) (temp_r3 & ~0xFFFFC000);
            var_f30 = -(((f32) var_f2 * __fres(lbl_80388974)) - lbl_80388978);
            break;
        case 3:
            var_f2 = lbl_80388980;
            var_r30 = 0x1456;
            var_r29 = 0x1457;
            var_f30 = (f32) (temp_r3 & ~0xFFFFC000) * __fres(lbl_80388974);
            break;
        default:
        case 0:
            var_r30 = 0x1454;
            var_r29 = 0x1457;
            var_f2 = (f64) (f32) (M2C_FIELD(arg0, s16 *, 0x13E) & 0x3FFF);
            var_f30 = -(((f32) var_f2 * __fres(lbl_80388974)) - lbl_80388978);
            break;
        }
        fn_80011CCC(&sp10, arg0 + 0xE4, (f32) var_f2);
        fn_8015D214(&sp10);
        /* add `extern f32 fn_80162250(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_80162250(var_r30, var_r29, var_f30, temp_f1);
    }
    return var_r3;
}
