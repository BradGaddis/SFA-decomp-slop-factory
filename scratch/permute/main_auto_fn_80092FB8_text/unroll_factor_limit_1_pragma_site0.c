#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 fn_80011CCC();              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802CAE80;
__declspec(section ".data") extern M2C_UNK lbl_802CAFF0;
extern s32 lbl_80385F5C;
extern s32 lbl_80385F60;
extern s32 lbl_80385F64;
extern s32 lbl_80385F68;
extern s32 lbl_80385F6C;

u32 fn_80092FB8(u32 arg0, u32 arg1) {
    M2C_UNK sp8;
    M2C_UNK *var_r25;
    f32 var_f1;
    s16 temp_r31;
    s32 temp_r3;
    s32 temp_r6;
    s32 var_r28;
    s32 var_r30;
    u32 temp_ret;

    if (arg1 != 0) {
        goto block_2;
    }
    return -1U;
block_2:
    temp_r31 = M2C_FIELD(arg1, s16 *, 4);
    temp_ret = fn_8016625C(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r30 = lbl_80385F64;
    temp_r3 = (temp_ret + 0x1F) & 0xFFFFFFE0;
    if (var_r30 >= 0x20) {
        goto block_5;
    }
    if (temp_r3 >= (s32) (lbl_80385F68 - lbl_80385F60)) {
        goto block_5;
    }
    temp_r6 = lbl_80385F5C + (lbl_80385F6C + lbl_80385F60);
    lbl_80385F60 += temp_r3;
    *((u8 *)&lbl_802CAE80 + (var_r30 * 4)) = temp_r6;
    lbl_80385F64 = var_r30 + 1;
    goto block_6;
block_5:
    var_r30 = -1;
block_6:
    if (var_r30 < 0) {
        goto block_11;
    }
    var_r28 = 0;
    var_r25 = &lbl_802CAFF0;
    goto loop_9;
block_8:
    fn_80014538(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    var_f1 = fn_80011CCC(var_r25, &sp8);
    var_r25 += 0x40;
    var_r28 += 1;
loop_9:
    if (var_r28 < temp_r31) {
        goto block_8;
    }
    fn_80166408(arg0, *((u8 *)&lbl_802CAE80 + (var_r30 * 4)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    fn_801668C8((void *) arg0, &lbl_802CAFF0);
block_11:
    return (u32) var_r30;
}