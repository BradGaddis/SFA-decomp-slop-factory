#include "types.h"

extern M2C_UNK fn_8001475C();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022CC40;
extern void *lbl_80385190;
extern u32 lbl_80385F00;
extern const f32 lbl_80388550;
extern const f32 lbl_80388560;

void fn_8008DD88(u32 arg0) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    M2C_UNK sp8;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    s32 var_r30;
    u8 *var_r31;
    u32 b0;

    __typeof__(fn_80070B80(temp_f31)) __m2c_bw1;
    if (arg0 != (u32) lbl_80385F00) {
        goto block_2;
    }
    fn_80177604();
    fn_801775E4();
    fn_80019BE0();
    fn_80019898();
    fn_80019C24(&lbl_8022CC40);
block_2:
    temp_f30 = lbl_80388550;
    var_r31 = (unsigned char *) (arg0 + 0x3C);
    var_r30 = 0;
    goto loop_8;
block_3:
    if (!(((M2C_FIELD(var_r31, f32 *, 0x38) * (M2C_FIELD(var_r31, f32 *, 0x2C) - M2C_FIELD(lbl_80385190, f32 *, 0x58))) + ((M2C_FIELD(var_r31, f32 *, 0x30) * (M2C_FIELD(var_r31, f32 *, 0x24) - M2C_FIELD(lbl_80385190, f32 *, 0x50))) + (M2C_FIELD(var_r31, f32 *, 0x34) * (M2C_FIELD(var_r31, f32 *, 0x28) - M2C_FIELD(lbl_80385190, f32 *, 0x54))))) < temp_f30)) {
        goto block_7;
    }
    if (!(M2C_FIELD(var_r31, f32 *, 0x3C) > temp_f30)) {
        goto block_7;
    }
    fn_80070C78(var_r31 + 0x24, ((s32)0), ((s32)0));
    temp_f31 = ((s32)0);
    ((s32)0);
    if (temp_f31 != lbl_80388550) {
        goto block_7;
    }
    fn_8001475C(&sp8, var_r31);
    sp2C += lbl_80388560 * M2C_FIELD(lbl_80385190, f32 *, 0x44);
    sp30 += lbl_80388560 * M2C_FIELD(lbl_80385190, f32 *, 0x48);
    sp34 += lbl_80388560 * M2C_FIELD(lbl_80385190, f32 *, 0x4C);
    __m2c_bw1 = (fn_80070B80(temp_f31));
    temp_f31_2 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8016106C((s32) M2C_FIELD(var_r31, s16 *, 0x44), 3);
    fn_80016D70((s32) M2C_FIELD(var_r31, s16 *, 0x44), (s32) &sp8, ((s32)0));
block_7:
    var_r31 += 0x48;
    var_r30 += 1;
loop_8:
    if (var_r30 < (s16) M2C_FIELD(arg0, s16 *, 0x38)) {
        goto block_3;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_11;
    }
    fn_80019898();
    fn_80019B90();
    fn_80177604();
    fn_801775E4();
block_11:
    return;
}
