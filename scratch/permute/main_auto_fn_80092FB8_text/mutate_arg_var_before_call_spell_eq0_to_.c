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
    s16 temp_r31;
    s32 temp_r3;
    s32 temp_r6;
    u32 temp_ret;
    s32 phi_r30;
    s32 phi_r28;
    f32 phi_f1;
    M2C_UNK *phi_r25;

    if (!arg1) {
        return -1U;
    }
    temp_r31 = M2C_FIELD(arg1, s16 *, 4);
    temp_ret = fn_8016625C(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    temp_r3 = (temp_ret + 0x1F) & 0xFFFFFFE0;
    phi_r30 = lbl_80385F64;
    phi_f1 = (*( f32 *)(void *)&(temp_ret));
    if (((s32) lbl_80385F64 < 0x20) && (temp_r3 < (s32) (lbl_80385F68 - lbl_80385F60))) {
        temp_r6 = lbl_80385F5C + (lbl_80385F6C + lbl_80385F60);
        lbl_80385F60 += temp_r3;
        *((u8 *)&lbl_802CAE80 + (lbl_80385F64 * 4)) = temp_r6;
        lbl_80385F64 += 1;
    } else {
        phi_r30 = -1;
    }
    if (phi_r30 >= 0) {
        phi_r28 = 0;
        phi_r25 = &lbl_802CAFF0;
loop_9:
        if (phi_r28 < temp_r31) {
            fn_80014538(phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            phi_r28 += 1;
            phi_f1 = fn_80011CCC(phi_r25, &sp8);
            phi_r25 += 0x40;
            goto loop_9;
        }
        fn_80166408(arg0, *((u8 *)&lbl_802CAE80 + (phi_r30 * 4)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
        fn_801668C8((void *) arg0, &lbl_802CAFF0);
    }
    return (u32) phi_r30;
}