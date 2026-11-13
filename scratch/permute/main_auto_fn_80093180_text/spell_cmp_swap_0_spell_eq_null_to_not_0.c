#include "types.h"

f32 fn_80011CCC(M2C_UNK *, M2C_UNK *);              /* extern */
M2C_UNK fn_8015D214(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802CAFF0;
__declspec(section ".data") extern M2C_UNK lbl_802CD490;

u32 fn_80093180(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r27;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r30;
    s32 var_r31;

    var_f1 = farg0;
    temp_f31 = var_f1;
    if (!arg1) {
        return -1U;
    }
    temp_r30 = M2C_FIELD(arg1, s16 *, 4);
    var_r27 = &lbl_802CAFF0;
    var_r31 = 0;
loop_4:
    if (temp_r30 > var_r31) {
        fn_80014538(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
        var_f1 = fn_80011CCC(var_r27, &sp8);
        var_r27 += 0x40;
        var_r31 += 1;
        goto loop_4;
    }
    fn_80011CCC(&lbl_802CD490, (M2C_UNK *) arg2);
    fn_8015D214(&lbl_802CD490);
    fn_80162418((s32) arg0, (s32) &lbl_802CAFF0, M2C_ERROR(/* Read from unset register $r5 */));
    return 0U;
}
