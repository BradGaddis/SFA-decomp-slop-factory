#include "types.h"

extern volatile u32 lbl_80386008;
extern const f32 lbl_80388B34;
extern volatile f32 lbl_80388B58;

u32 fn_800A1460(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *sp;
    u8 sp_frame[256] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u32 *)(sp_frame - 0x10))
#define arg_sp14 (*(u32 *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))

    s32 temp_r30;

    temp_r30 = M2C_FIELD(sp, s32 *, 8);
    fn_8017B684((s32) arg0, &arg_sp14, &arg_sp10, NULL);
    ((s32)0);
    if (farg6 != lbl_80388B34) {
        goto block_2;
    }
    arg_sp14 = fn_801EFB1C(farg6, ((s32)0));
block_2:
    ((s32)0);
    if (farg7 != lbl_80388B34) {
        goto block_4;
    }
    /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    arg_sp10 = fn_801EFB1C(farg7, ((s32)0));
block_4:
    arg_sp28 = farg0;
    arg_sp20 = (f32) arg1;
    arg_sp24 = (f32) arg2;
    arg_sp30 = farg4;
    arg_sp34 = farg5;
    arg_sp38 = (f32) arg_sp14;
    arg_sp3C = (f32) arg_sp10;
    arg_sp40 = farg2;
    arg_sp44 = farg3;
    arg_sp48 = arg6;
    arg_sp4C = arg7;
    arg_sp50 = (f32) (u8) arg3 / lbl_80388B58;
    arg_sp54 = (f32) (u8) arg4 / lbl_80388B58;
    arg_sp58 = (f32) (u8) arg5 / lbl_80388B58;
    arg_sp5C = farg1;
    arg_sp60 = temp_r30;
    if ((u32) lbl_80386008 == 0U) {
        goto block_6;
    }
    arg_sp60 = temp_r30 | 0x20000;
block_6:
    arg_sp64 = arg0;
    return fn_8016F89C((u32) &arg_sp20);
}
