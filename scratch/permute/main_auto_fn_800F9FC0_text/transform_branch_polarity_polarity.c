#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
 M2C_UNK fn_80108CD8(M2C_UNK, M2C_UNK);
 M2C_UNK fn_80108DA4(M2C_UNK);
 M2C_UNK fn_8015E8A8(void *, void *, void *);
 M2C_UNK fn_8015ECE4();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
 f32 lbl_80385AF8;
 const f32 lbl_80389BE4;
 const f32 lbl_80389BF0;
 f32 lbl_80389BF4;
 f32 lbl_80389C00;
 const f32 lbl_80389C04;
 const f32 lbl_80389C08;
 const f32 lbl_80389C0C;
 const f32 lbl_80389C10;

 u32 fn_800F9FC0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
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
    f32 temp_f14;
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
    s32 temp_r30;
    s32 temp_r3_2;
    u32 var_r27;
    u32 var_r28;
    u8 *temp_r3;
    u8 *temp_r3_3;

    var_f16 = lbl_80389BE4;
    arg_sp48 = farg0;
    var_r28 = 0;
    var_r27 = 0U;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x10)) {
        goto block_2;
    }
    return 0U;
block_2:
    if (var_f16 != farg0) {
        goto block_4;
    }
    return 0U;
block_4:
    if (!(arg3 & 2)) {
        goto block_6;
    }
    arg_sp48 = (lbl_80389BF0 * farg0) / (lbl_80389BF4 * lbl_80385AF8);
block_6:
    arg_sp48 *= (f32) arg4;
    temp_r3 = (unsigned char *) (fn_80108CD8((s32) arg0, M2C_FIELD(arg1, M2C_UNK *, 0)));
    temp_f6 = M2C_FIELD(arg2, M2C_UNK *, 0);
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
    temp_r30 = fn_80108DA4((s32) arg0);
    temp_f30 = lbl_80389C00;
    temp_f31 = lbl_80389C04;
    goto loop_20;
block_8:
    temp_f14 = var_f16;
    M2C_FIELD(arg2, u8 ***, 0) = (unsigned char **)(u32) ((f32) (M2C_FIELD(arg2, M2C_UNK *, 0) + var_f15));
    temp_f6_2 = M2C_FIELD(arg2, M2C_UNK *, 0);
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
        goto block_12;
    }
    if (!(lbl_80389C0C != var_f15)) {
        return var_r28;
    }
        goto block_11;
        }
        var_r27 = 1U;
        goto block_14;
        block_11:
        var_f16 = temp_f14;
        M2C_FIELD(arg2, M2C_UNK *, 0) = temp_f17;
        var_f15 *= lbl_80389C10;
        block_12:
        arg_sp30 = arg_sp20;
        arg_sp34 = arg_sp24;
        arg_sp38 = arg_sp28;
        loop_13:
        temp_f17 = M2C_FIELD(arg2, M2C_UNK *, 0);
        if (temp_f17 < temp_f30) {
        goto block_8;
        }
        block_14:
        if (var_r27 != 0U) {
        goto loop_20;
        }
        M2C_FIELD(arg1, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg1, M2C_UNK *, 0) + 1));
        M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_80389BE4;
        temp_r3_2 = M2C_FIELD(arg1, M2C_UNK *, 0);
        if (temp_r3_2 < temp_r30) {
        goto block_19;
        }
        if ((s32) (arg3 & 1) == 0) {
        goto block_18;
        }
        M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
        M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_80389BE4;
        goto block_19;
        block_18:
        M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (temp_r3_2 - 1);
        var_r27 = 1U;
        var_r28 = 1;
        M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_80389C00;
        block_19:
        temp_r3_3 = (unsigned char *) (fn_80108CD8((s32) arg0, M2C_FIELD(arg1, M2C_UNK *, 0)));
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
        loop_20:
        if (var_r27 == 0U) {
        goto loop_13;
}
