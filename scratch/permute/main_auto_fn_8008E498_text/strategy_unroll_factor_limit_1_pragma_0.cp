#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016D70(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80070B80(M2C_UNK);
extern "C" M2C_UNK fn_80070C78(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016106C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801775E4();
extern "C" M2C_UNK fn_80177604();

extern "C" M2C_UNK fn_8001475C(void *, void *);             /* extern */
extern "C" u32 lbl_80385F08;
extern "C" f32 lbl_80388578;

extern "C" void fn_8008E498(u32 arg0) {
    M2C_UNK sp8;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    u8 *var_r31;
    s32 var_r30;

    __typeof__(fn_80070B80(temp_f31)) __m2c_bw1;
    if (arg0 != (u32) lbl_80385F08) {
        goto block_2;
    }
    fn_80177604();
    fn_801775E4();
block_2:
    temp_f30 = lbl_80388578;
    var_r31 = (unsigned char *) (arg0 + 0x3C);
    var_r30 = 0;
    goto loop_7;
block_3:
    if (!(M2C_FIELD(var_r31, f32 *, 0x30) > temp_f30)) {
        goto block_6;
    }
    fn_80070C78( (void *)(M2C_UNK)(var_r31 + 0x24) , ((s32)0), ((s32)0));
    temp_f31 = ((s32)0);
    ((s32)0);
    if (temp_f31 != lbl_80388578) {
        goto block_6;
    }
    fn_8001475C(&sp8, (void *)(M2C_UNK)(var_r31) );
    __m2c_bw1 = (fn_80070B80(temp_f31));
    temp_f31_2 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8016106C((s32) M2C_FIELD(var_r31, s16 *, 0x38), 3);
    fn_80016D70((s32) M2C_FIELD(var_r31, s16 *, 0x38), (s32) &sp8, ((s32)0));
    fn_8016106C((s32) M2C_FIELD(var_r31, s16 *, 0x38), 1);
block_6:
    var_r31 += 0x3C;
    var_r30 += 1;
loop_7:
    if (var_r30 < (s16) M2C_FIELD(arg0, s16 *, 0x38)) {
        goto block_3;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_10;
    }
    fn_80177604();
    fn_801775E4();
block_10:
    return;
}
