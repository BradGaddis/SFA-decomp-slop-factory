#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80106CEC(M2C_UNK);
extern "C" M2C_UNK fn_80106D18();
extern "C" M2C_UNK fn_8010712C(M2C_UNK);
extern "C" M2C_UNK fn_8015E8A8(void *, void *, void *);
extern "C" M2C_UNK fn_8015ECE4();

extern "C" f32 lbl_80385AF8;
extern "C" const f32 lbl_80389BE4;
extern "C" f32 lbl_80389BF0;
extern "C" const f32 lbl_80389BF4;
extern "C" f32 lbl_80389C00;
extern "C" const f32 lbl_80389C04;
extern "C" f32 lbl_80389C08;
extern "C" const f32 lbl_80389C0C;
extern "C" const f32 lbl_80389C10;

extern "C" u32 fn_800F9BA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 __m2c_bw1;
    u8 sp_frame[304] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 __attribute__((aligned(16))) temp_f14;
    f32 temp_f17;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f15;
    f32 var_f16;
    f32 var_f18;
    f32 var_f19;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    s32 temp_r31;
    s32 temp_r3_2;
    u32 var_r28;
    u32 var_r29;
    u8 *temp_r3;
    u8 *temp_r3_3;

    var_f16 = lbl_80389BE4;
    arg_sp48 = farg0;
    var_r29 = 0;
    var_r28 = 0U;
    if (var_f16 != farg0) {
        goto block_2;
    }
    return 0U;
block_2:
    if (!(arg2 & 2)) {
        goto block_4;
    }
    arg_sp48 = (lbl_80389BF0 * farg0) / (lbl_80389BF4 * lbl_80385AF8);
block_4:
    arg_sp48 *= (f32) arg3;
    temp_r3 = (unsigned char *) (fn_80106CEC(M2C_FIELD(arg0, M2C_UNK *, 0)));
    temp_f6 = M2C_FIELD(arg1, M2C_UNK *, 0);
    temp_f2 = temp_f6 * temp_f6;
    temp_f5 = lbl_80389C00 - temp_f6;
    var_f26 = M2C_FIELD(temp_r3, f32 *, 0xC);
    var_f25 = M2C_FIELD(temp_r3, f32 *, 0x10);
    var_f24 = M2C_FIELD(temp_r3, f32 *, 0x14);
    temp_f4 = temp_f5 * temp_f5;
    var_f29 = M2C_FIELD(temp_r3, f32 *, 0);
    var_f28 = M2C_FIELD(temp_r3, f32 *, 4);
    var_f27 = M2C_FIELD(temp_r3, f32 *, 8);
    temp_f3 = temp_f2 * temp_f6;
    var_f23 = M2C_FIELD(temp_r3, f32 *, 0x18);
    temp_f4_2 = temp_f4 * temp_f5;
    var_f22 = M2C_FIELD(temp_r3, f32 *, 0x1C);
    temp_f5_2 = lbl_80389C04 * temp_f5 * temp_f2;
    var_f21 = M2C_FIELD(temp_r3, f32 *, 0x20);
    temp_f0 = lbl_80389C04 * temp_f4 * temp_f6;
    var_f20 = M2C_FIELD(temp_r3, f32 *, 0x24);
    var_f19 = M2C_FIELD(temp_r3, f32 *, 0x28);
    var_f18 = M2C_FIELD(temp_r3, f32 *, 0x2C);
    arg_sp30 = (temp_f3 * var_f20) + ((var_f23 * temp_f5_2) + ((temp_f4_2 * var_f29) + (var_f26 * temp_f0)));
    arg_sp34 = (temp_f3 * var_f19) + ((var_f22 * temp_f5_2) + ((temp_f4_2 * var_f28) + (var_f25 * temp_f0)));
    arg_sp38 = (temp_f3 * var_f18) + ((var_f21 * temp_f5_2) + ((temp_f4_2 * var_f27) + (var_f24 * temp_f0)));
    var_f15 = lbl_80389C08;
    temp_r31 = fn_80106D18();
    temp_f30 = lbl_80389C00;
    temp_f31 = lbl_80389C04;
    goto loop_18;
block_6:
    temp_f14 = var_f16;
    M2C_FIELD(arg1, u8 ***, 0) = (unsigned char **)(u32) ((f32) (M2C_FIELD(arg1, M2C_UNK *, 0) + var_f15));
    temp_f6_2 = M2C_FIELD(arg1, M2C_UNK *, 0);
    temp_f5_3 = temp_f30 - temp_f6_2;
    temp_f2_2 = temp_f6_2 * temp_f6_2;
    temp_f4_3 = temp_f5_3 * temp_f5_3;
    temp_f3_2 = temp_f2_2 * temp_f6_2;
    temp_f4_4 = temp_f4_3 * temp_f5_3;
    temp_f5_4 = temp_f31 * temp_f5_3 * temp_f2_2;
    temp_f0_2 = temp_f31 * temp_f4_3 * temp_f6_2;
    arg_sp20 = (temp_f3_2 * var_f20) + ((var_f23 * temp_f5_4) + ((temp_f4_4 * var_f29) + (var_f26 * temp_f0_2)));
    arg_sp24 = (temp_f3_2 * var_f19) + ((var_f22 * temp_f5_4) + ((temp_f4_4 * var_f28) + (var_f25 * temp_f0_2)));
    arg_sp28 = (temp_f3_2 * var_f18) + ((var_f21 * temp_f5_4) + ((temp_f4_4 * var_f27) + (var_f24 * temp_f0_2)));
    fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
    __m2c_bw1 = (fn_8015ECE4());
    var_f16 += (*( f32 *)(void *)&__m2c_bw1);
    if (!(var_f16 >= arg_sp48)) {
        goto block_10;
    }
    if (lbl_80389C0C != var_f15) {
        goto block_9;
    }
    var_r28 = 1U;
    goto block_12;
block_9:
    var_f16 = temp_f14;
    M2C_FIELD(arg1, M2C_UNK *, 0) = temp_f17;
    var_f15 *= lbl_80389C10;
block_10:
    arg_sp30 = arg_sp20;
    arg_sp34 = arg_sp24;
    arg_sp38 = arg_sp28;
loop_11:
    temp_f17 = M2C_FIELD(arg1, M2C_UNK *, 0);
    if (temp_f17 < temp_f30) {
        goto block_6;
    }
block_12:
    if (var_r28 != 0U) {
        goto loop_18;
    }
    M2C_FIELD(arg0, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg0, M2C_UNK *, 0) + 1));
    M2C_FIELD(arg1, M2C_UNK *, 0) = (f32) lbl_80389BE4;
    temp_r3_2 = M2C_FIELD(arg0, M2C_UNK *, 0);
    if (temp_r3_2 < temp_r31) {
        goto block_17;
    }
    if ((s32) (arg2 & 1) == 0) {
        goto block_16;
    }
    M2C_FIELD(arg0, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg1, M2C_UNK *, 0) = (f32) lbl_80389BE4;
    fn_8010712C(0U);
    goto block_17;
block_16:
    M2C_FIELD(arg0, M2C_UNK *, 0) = (s32) (temp_r3_2 - 1);
    var_r28 = 1U;
    var_r29 = 1;
    M2C_FIELD(arg1, M2C_UNK *, 0) = (f32) lbl_80389C00;
block_17:
    temp_r3_3 = (unsigned char *) (fn_80106CEC(M2C_FIELD(arg0, M2C_UNK *, 0)));
    var_f29 = M2C_FIELD(temp_r3_3, f32 *, 0);
    var_f28 = M2C_FIELD(temp_r3_3, f32 *, 4);
    var_f27 = M2C_FIELD(temp_r3_3, f32 *, 8);
    var_f26 = M2C_FIELD(temp_r3_3, f32 *, 0xC);
    var_f25 = M2C_FIELD(temp_r3_3, f32 *, 0x10);
    var_f24 = M2C_FIELD(temp_r3_3, f32 *, 0x14);
    var_f23 = M2C_FIELD(temp_r3_3, f32 *, 0x18);
    var_f22 = M2C_FIELD(temp_r3_3, f32 *, 0x1C);
    var_f21 = M2C_FIELD(temp_r3_3, f32 *, 0x20);
    var_f20 = M2C_FIELD(temp_r3_3, f32 *, 0x24);
    var_f19 = M2C_FIELD(temp_r3_3, f32 *, 0x28);
    var_f18 = M2C_FIELD(temp_r3_3, f32 *, 0x2C);
loop_18:
    if (var_r28 == 0U) {
        goto loop_11;
    }
    return var_r29;
}
