#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802BD060;
__declspec(section ".data") extern M2C_UNK lbl_802BD080;
__declspec(section ".data") extern M2C_UNK lbl_802C0358;
__declspec(section ".data") extern M2C_UNK lbl_802C0364;
extern s32 lbl_80385190;
extern u8 *lbl_80385DD0;
extern M2C_UNK lbl_80385ED0;
extern f32 lbl_80385ED4;
extern f32 lbl_80385ED8;
extern s16 lbl_80385EDC;
extern const f32 lbl_803884C4;

void fn_8008ADC0(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK *var_r4;
    f32 temp_f2;
    f32 var_f3;
    s32 temp_r0;
    u32 temp_ret;

    fn_8008C328(lbl_80385190 + 0x50, lbl_80385190 + 0x44, (u32) &lbl_80385ED4, (u32) &lbl_80385ED8, (u32) &lbl_802C0358, 0U, (u32) &lbl_80385ED0, 0x7FFU, farg0, farg1, farg2, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    if ((void *) lbl_80385DD0 == NULL) {
        goto block_3;
    }
    if (fn_8003FC38() == 0) {
        goto block_3;
    }
    var_f3 = lbl_803884C4 / M2C_FIELD((lbl_80385DD0 + (fn_8003FC38() * 4)), f32 *, 0x3C);
    goto block_4;
block_3:
    var_f3 = lbl_803884C4;
block_4:
    temp_r0 = arg0 * 4;
    temp_f2 = (var_f3 * *((u8 *)&lbl_802BD060 + temp_r0)) + *((u8 *)&lbl_802BD080 + temp_r0);
    lbl_80385ED4 *= temp_f2;
    lbl_80385ED8 *= temp_f2;
    if ((void *) lbl_80385DD0 == NULL) {
        goto block_6;
    }
    var_r4 = M2C_FIELD(lbl_80385DD0, M2C_UNK **, 0x1C);
    M2C_FIELD(&lbl_802C0364, f32 *, 0) = (f32) M2C_FIELD(var_r4, f32 *, 0);
    M2C_FIELD(&lbl_802C0364, f32 *, 4) = (f32) M2C_FIELD(var_r4, f32 *, 4);
    M2C_FIELD(&lbl_802C0364, f32 *, 8) = (f32) M2C_FIELD(var_r4, f32 *, 8);
    lbl_80385EDC = M2C_FIELD(var_r4, s16 *, 0x10);
    goto block_7;
block_6:
    var_r4 = &lbl_802C0358;
    M2C_FIELD(&lbl_802C0364, f32 *, 0) = (f32) M2C_FIELD(&lbl_802C0358, f32 *, 0);
    M2C_FIELD(&lbl_802C0364, f32 *, 4) = (f32) M2C_FIELD(&lbl_802C0358, f32 *, 4);
    M2C_FIELD(&lbl_802C0364, f32 *, 8) = (f32) M2C_FIELD(&lbl_802C0358, f32 *, 8);
    lbl_80385EDC = 0;
block_7:
    fn_8016255C((s32) lbl_80385EDC, (s32) var_r4, (s32) lbl_80385DD0);
    fn_801625C0((s32) &lbl_802C0358, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    temp_ret = fn_80176098(M2C_FIELD(&lbl_802C0364, f32 *, 0), M2C_FIELD(&lbl_802C0364, f32 *, 4), M2C_FIELD(&lbl_802C0364, f32 *, 8), lbl_803884C4);
    fn_801761A8(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
    fn_80176218(3U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_80162610(1);
    return;
}
