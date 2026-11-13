#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8016F89C(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80225D50;
extern "C" M2C_UNK lbl_803851D8;
extern "C" f32 lbl_80385CE8;
extern "C" f32 lbl_80385CEC;
extern "C" s32 lbl_80385D00;
extern "C" const f32 lbl_80387370;
extern "C" const f32 lbl_80387380;
extern "C" f32 lbl_803873A8;
extern "C" f32 lbl_8038741C;

extern "C" u32 fn_80038E68(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(u32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f2;
    s16 temp_r5;
    s32 temp_r0;
    s32 var_r28;
    u32 temp_r3;
    u8 *temp_r10;
    u8 *temp_r5_2;

    var_f2 = farg1;
    temp_r5 = -(s16) arg2;
    arg_sp10 = (f32) (s16) arg0;
    temp_r10 = (unsigned char *) (*((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + (arg4 << 5));
    arg_sp18 = lbl_803873A8;
    arg_sp14 = (f32) (s16) arg1;
    arg_sp20 = lbl_80387370;
    arg_sp24 = lbl_80387370;
    arg_sp28 = (f32) M2C_FIELD(temp_r10, s16 *, 4);
    temp_f31 = (f32) temp_r5 * lbl_80385CE8;
    temp_f30 = (f32) temp_r5 * lbl_80385CEC;
    arg_sp2C = (f32) M2C_FIELD(temp_r10, s16 *, 6);
    if ((s32) arg6 != 0) {
        goto block_2;
    }
    temp_f0 = M2C_FIELD(temp_r10, f32 *, 8);
    arg_sp30 = temp_f0 * lbl_80385CE8;
    arg_sp34 = temp_f0 * lbl_80385CEC;
    goto block_3;
block_2:
    temp_f0_2 = M2C_FIELD(temp_r10, f32 *, 8);
    arg_sp30 = temp_f0_2;
    arg_sp34 = temp_f0_2;
block_3:
    arg_sp38 = 0U;
    arg_sp3C = 0;
    arg_sp40 = M2C_FIELD(temp_r10, f32 *, 0x10);
    arg_sp44 = M2C_FIELD(temp_r10, f32 *, 0x14);
    arg_sp48 = M2C_FIELD(temp_r10, f32 *, 0x18);
    arg_sp4C = M2C_FIELD(temp_r10, f32 *, 0x1C);
    arg_sp50 = 0x01020004;
    arg_sp54 = M2C_FIELD(temp_r10, s32 *, 0);
    if ((s32) arg5 < 0) {
        goto block_5;
    }
    temp_r0 = arg5 * 0x10;
    arg_sp4C = lbl_80387380;
    temp_r5_2 = (u8 *)&temp_r0 + lbl_80225D50;
    arg_sp40 = *((u8 *)&lbl_80225D50 + temp_r0);
    arg_sp44 = M2C_FIELD(temp_r5_2, f32 *, 4);
    arg_sp48 = M2C_FIELD(temp_r5_2, f32 *, 8);
block_5:
    ((s32)0);
    if (var_f2 != lbl_80387370) {
        goto block_7;
    }
    var_f2 = lbl_80387380;
block_7:
    arg_sp4C = var_f2;
    arg_sp3C = 0;
    var_r28 = 0;
    arg_sp38 = arg3;
    arg_sp18 -= lbl_8038741C + farg0;
loop_8:
  temp_f1 = fn_8015EFD0((s32) arg_sp38);
     /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
     temp_f28 = fn_8015F068((s32) arg_sp38);
    arg_sp10 = -((temp_f28 * temp_f30) - ((temp_f1 * temp_f31) + (f32) (s16) arg0));
    arg_sp14 = (temp_f1 * temp_f30) + ((temp_f28 * temp_f31) + (f32) (s16) arg1);
    fn_8016F89C((u32) &arg_sp10);
    temp_r3 = arg_sp38;
    var_r28 += 1;
    arg_sp38 = temp_r3 + 0x4000;
    if (var_r28 < 4) {
        goto loop_8;
    }
    return temp_r3;
}
