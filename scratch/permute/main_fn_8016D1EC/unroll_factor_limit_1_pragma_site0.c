#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA330;
__declspec(section ".data") extern M2C_UNK lbl_802FA358;
extern u32 lbl_8038593C;
extern s32 lbl_8038696C;
extern u32 lbl_80386974;
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern f32 lbl_8038ACDC;
extern f32 lbl_8038ACF8;
extern const f32 lbl_8038ACFC;
extern const f32 lbl_8038AD00;
extern const f32 lbl_8038AD04;
extern const f32 lbl_8038AD08;

u32 fn_8016D1EC(u32 arg0) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f31;
    f32 var_f31;
    f32 var_f3;
    u32 *var_r30;
    u32 *var_r30_2;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r3;
    u32 var_r0;
    u32 var_r4;
    void *temp_r3_2;
    void *temp_r3_3;

    f32 __m2c_bw1;
  var_r5 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
     temp_r3_2 = M2C_FIELD(arg0, void **, 0x88);
    if (var_r5 != NULL) {
        goto block_2;
    }
    var_r0 = 0U;
    goto block_44;
block_2:
    var_r4 = M2C_FIELD(temp_r3_2, u32 *, 0x10);
    if (var_r4 & 1) {
        goto loop_16;
    }
    var_r5 = NULL;
    goto block_17;
block_5:
    if ((s32) temp_r0 == 2) {
        goto block_14;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_10;
    }
    if ((s32) temp_r0 == 0) {
        goto block_12;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_13;
    }
    goto loop_16;
block_10:
    if ((s32) temp_r0 >= 4) {
        goto loop_16;
    }
    goto block_15;
block_12:
    var_r5 += 0x18;
    goto loop_16;
block_13:
    var_r5 += 0x18;
    goto loop_16;
block_14:
    var_r5 += 8;
    goto loop_16;
block_15:
    var_r5 += 8;
loop_16:
    temp_r0 = *var_r5;
    if (temp_r0 != 0U) {
        goto block_5;
    }
block_17:
    if (var_r5 == NULL) {
        goto block_19;
    }
    M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5, f32 *, 4) * *((u8 *)&lbl_802FA330 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5, f32 *, 8) * *((u8 *)&lbl_802FA358 + (M2C_FIELD(var_r5, s32 *, 0x14) * 4)));
    PSMTXTrans(arg0 + 0x2C, (s32) &lbl_802FA358, (s32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_43;
block_19:
    if (var_r4 & 2) {
        goto block_21;
    }
    var_r30 = NULL;
    goto block_34;
block_21:
    var_r30 = M2C_FIELD(temp_r3_2, u32 **, 0x14);
    goto loop_33;
block_22:
    if ((s32) temp_r0_2 == 2) {
        goto block_31;
    }
    if ((s32) temp_r0_2 >= 2) {
        goto block_27;
    }
    if ((s32) temp_r0_2 == 0) {
        goto block_29;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_30;
    }
    goto loop_33;
block_27:
    if ((s32) temp_r0_2 >= 4) {
        goto loop_33;
    }
    goto block_32;
block_29:
    var_r30 += 0x18;
    goto loop_33;
block_30:
    var_r30 += 0x18;
    goto loop_33;
block_31:
    var_r30 += 8;
    goto loop_33;
block_32:
    var_r30 += 8;
loop_33:
    temp_r0_2 = *var_r30;
    if (temp_r0_2 != 1U) {
        goto block_22;
    }
block_34:
    if (var_r30 == NULL) {
        goto block_42;
    }
    if ((u32) lbl_8038593C == 0U) {
        goto block_41;
    }
    if ((u32) M2C_FIELD(var_r30, u32 *, 0x14) == (u32) lbl_80386974) {
        goto block_41;
    }
    M2C_FIELD(var_r30, u32 *, 0x14) = (u32) lbl_80386974;
    temp_f31 = M2C_FIELD(var_r30, f32 *, 4);
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(temp_f31, M2C_ERROR(/* Read from unset register $f2 */))) / temp_f31);
    if (!(M2C_FIELD(var_r30, f32 *, 4) < lbl_8038ACC8)) {
        goto block_39;
    }
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0xC));
block_39:
    var_r4 = lbl_80386974;
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((f32) (lbl_80386974 % fn_801EFB1C(fabs(M2C_FIELD(var_r30, f32 *, 8)), (f32) lbl_8038ACD0)) / M2C_FIELD(var_r30, f32 *, 8));
    if (!(M2C_FIELD(var_r30, f32 *, 8) < lbl_8038ACC8)) {
        goto block_41;
    }
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) (lbl_8038ACCC + M2C_FIELD(var_r30, f32 *, 0x10));
block_41:
    PSMTXTrans(arg0 + 0x2C, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_43;
block_42:
    var_r0 = 0U;
    goto block_44;
block_43:
    var_r0 = 1U;
block_44:
    if (var_r0 == 0U) {
        goto block_62;
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x88);
    if (M2C_FIELD(temp_r3_3, s32 *, 0x10) & 2) {
        goto block_47;
    }
    var_r30_2 = NULL;
    goto block_60;
block_47:
    var_r30_2 = M2C_FIELD(temp_r3_3, u32 **, 0x14);
    goto loop_59;
block_48:
    if ((s32) temp_r0_3 == 2) {
        goto block_57;
    }
    if ((s32) temp_r0_3 >= 2) {
        goto block_53;
    }
    if ((s32) temp_r0_3 == 0) {
        goto block_55;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_56;
    }
    goto loop_59;
block_53:
    if ((s32) temp_r0_3 >= 4) {
        goto loop_59;
    }
    goto block_58;
block_55:
    var_r30_2 += 0x18;
    goto loop_59;
block_56:
    var_r30_2 += 0x18;
    goto loop_59;
block_57:
    var_r30_2 += 8;
    goto loop_59;
block_58:
    var_r30_2 += 8;
loop_59:
    temp_r0_3 = *var_r30_2;
    if (temp_r0_3 != 1U) {
        goto block_48;
    }
block_60:
    if (var_r30_2 == NULL) {
        goto block_62;
    }
    var_f31 = lbl_8038ACF8 * fn_8015F068((s32) (lbl_8038ACFC * (lbl_8038AD00 * M2C_FIELD(var_r30_2, f32 *, 0xC))));
    var_f3 = lbl_8038ACF8 * fn_8015F068((s32) (lbl_8038ACFC * (lbl_8038AD00 * M2C_FIELD(var_r30_2, f32 *, 0x10))));
    goto block_63;
block_62:
    var_f31 = lbl_8038AD04 * fn_8015F068((lbl_8038696C << 0x10) / 300);
    var_f3 = lbl_8038AD08 * fn_8015F068((lbl_8038696C << 0x10) / 300);
block_63:
    spC = lbl_8038ACC8;
    sp8 = var_f31 * lbl_8038ACDC;
    sp10 = lbl_8038ACC8;
    sp14 = lbl_8038ACC8;
    sp18 = var_f3 * lbl_8038ACDC;
    *((s32 *) &sp1C) = lbl_8038ACC8;
    __m2c_bw1 = (fn_801828EC(1U, (u32) &sp8, 1U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)));
    fn_8016E80C(arg0, 1U, (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x1E);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 3);
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 0U, 0U, 0U, 0x7DU);
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = 0x3C;
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x39) + 4, 0U, 0x7DU);
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    M2C_FIELD(arg0, s32 *, 0x70) = (s32) (M2C_FIELD(arg0, s32 *, 0x70) + 1);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x74);
    M2C_FIELD(arg0, u32 *, 0x74) = (u32) (temp_r3 + 1);
    return temp_r3;
}
