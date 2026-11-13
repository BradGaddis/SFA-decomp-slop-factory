#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800238AC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015E904(void *, void *);
extern "C" M2C_UNK fn_8015EA1C(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EAE8(void *, void *);

extern "C" f32 lbl_80385AA8;
extern "C" const f32 lbl_80387068;
extern "C" f32 lbl_8038706C;
extern "C" const f32 lbl_80387070;
extern "C" f32 lbl_80387074;
extern "C" const f64 lbl_80387078;
extern "C" f64 lbl_80387080;

extern "C" u32 fn_80023E60(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 sp_frame[68] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f8_2;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f28;
    f32 temp_f9;
    f32 var_f4;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    s32 temp_r3;
    s32 var_r0;

    if (arg5 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_f3 = M2C_FIELD(arg3, f32 *, 0x18);
    temp_f31 = M2C_FIELD(arg5, f32 *, 0xC) + temp_f3;
    temp_f30 = M2C_FIELD(arg5, f32 *, 0x10) + temp_f3;
    temp_f29 = M2C_FIELD(arg5, f32 *, 0x14) + temp_f3;
    fn_800238AC((s32) &arg_sp40, (s32) &arg_sp30, (s32) arg3, arg3 + 0xC, (s32) arg6, (s32) arg7);
    temp_f11 = arg_sp40 / temp_f31;
    temp_f8 = arg_sp30 - arg_sp40;
    temp_f7 = arg_sp34 - arg_sp44;
    temp_f5 = arg_sp44 / temp_f30;
    arg_sp40 = temp_f11;
    arg_sp30 = temp_f8;
    arg_sp34 = temp_f7;
    temp_f9 = temp_f8 / temp_f31;
    arg_sp44 = temp_f5;
    temp_f0 = arg_sp38 - arg_sp48;
    arg_sp30 = temp_f9;
    temp_f7_2 = temp_f7 / temp_f30;
    arg_sp38 = temp_f0;
    temp_f10 = arg_sp48 / temp_f29;
    arg_sp34 = temp_f7_2;
    temp_f8_2 = temp_f0 / temp_f29;
    arg_sp48 = temp_f10;
    arg_sp38 = temp_f8_2;
    temp_f0_2 = (temp_f8_2 * temp_f8_2) + ((temp_f7_2 * temp_f7_2) + (temp_f9 * temp_f9));
    temp_f5_2 = lbl_80387068 * ((temp_f8_2 * temp_f10) + ((temp_f9 * temp_f11) + (temp_f7_2 * temp_f5)));
    temp_f6 = (temp_f5_2 * temp_f5_2) - (lbl_8038706C * temp_f0_2 * (((temp_f10 * temp_f10) + ((temp_f11 * temp_f11) + (temp_f5 * temp_f5))) - lbl_80387070));
    ((s32)0);
    if (temp_f6 >= lbl_80387074) {
        goto block_25;
    }
    if (!(temp_f6 > lbl_80387074)) {
        goto block_5;
    }
    temp_f2 = __frsqrte(temp_f6);
    temp_f2_2 = lbl_80387078 * temp_f2 * -(((f64) temp_f6 * (temp_f2 * temp_f2)) - lbl_80387080);
    temp_f2_3 = lbl_80387078 * temp_f2_2 * -(((f64) temp_f6 * (temp_f2_2 * temp_f2_2)) - lbl_80387080);
    var_f4 = (f32) ((f64) temp_f6 * (lbl_80387078 * temp_f2_3 * -(((f64) temp_f6 * (temp_f2_3 * temp_f2_3)) - lbl_80387080)));
    goto block_21;
block_5:
    if (!(temp_f6 < lbl_80387074)) {
        goto block_7;
    }
    var_f4 = lbl_80385AA8;
    goto block_21;
block_7:
    arg_sp10 = temp_f6;
    temp_r3 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_11;
    }
    keep the source, add -opt nocse so 0x7F800000 is reloaded per chain {
        goto block_17;
    }
    if (temp_r3 == 0) {
        goto block_14;
    }
    goto block_17;
block_11:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_13;
    }
    var_r0 = 1;
    goto block_18;
block_13:
    var_r0 = 2;
    goto block_18;
block_14:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_16;
    }
    var_r0 = 5;
    goto block_18;
block_16:
    var_r0 = 3;
    goto block_18;
block_17:
    var_r0 = 4;
block_18:
    if (var_r0 != 1) {
        goto block_20;
    }
    var_f4 = lbl_80385AA8;
    goto block_21;
block_20:
    var_f4 = temp_f6;
block_21:
    temp_f28 = (-temp_f5_2 - var_f4) / (lbl_80387068 * temp_f0_2);
    if (temp_f28 < lbl_80387074) {
        goto block_23;
    }
    ((s32)0);
    if (temp_f28 != M2C_FIELD(arg0, M2C_UNK *, 0)) {
        goto block_24;
    }
block_23:
    return 0U;
block_24:
    arg_sp20 = (arg_sp30 * temp_f28) + arg_sp40;
    arg_sp24 = (arg_sp34 * temp_f28) + arg_sp44;
    arg_sp28 = (arg_sp38 * temp_f28) + arg_sp48;
    fn_8015D214((s32) arg4);
    fn_8015EAE8((void *) arg2, &arg_sp20);
    fn_8015E904((void *) arg2, (void *) arg2);
    arg_sp20 *= temp_f31;
    arg_sp24 *= temp_f30;
    arg_sp28 *= temp_f29;
    fn_8015EA1C((void *) arg1, &arg_sp20, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, M2C_UNK *, 0) = temp_f28;
    return 1U;
block_25:
    return 0U;
}
