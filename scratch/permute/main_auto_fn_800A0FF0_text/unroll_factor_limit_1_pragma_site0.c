#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 lbl_80386008;
extern const f32 lbl_80388B34;
extern f32 lbl_80388B38;
extern const f32 lbl_80388B48;

u32 fn_800A0FF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x28))
#define arg_sp10 (*(u32 *)(sp_frame - 0x18))
#define arg_sp14 (*(u32 *)(sp_frame - 0x14))
#define arg_sp20 (*(f32 *)(sp_frame - 0x8))
#define arg_sp24 (*(f32 *)(sp_frame - 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x8))
#define arg_sp34 (*(f32 *)(sp_frame + 0xC))
#define arg_sp38 (*(f32 *)(sp_frame + 0x10))
#define arg_sp3C (*(f32 *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x18))
#define arg_sp44 (*(f32 *)(sp_frame + 0x1C))
#define arg_sp48 (*(s32 *)(sp_frame + 0x20))
#define arg_sp4C (*(s32 *)(sp_frame + 0x24))
#define arg_sp50 (*(f32 *)(sp_frame + 0x28))
#define arg_sp54 (*(f32 *)(sp_frame + 0x2C))
#define arg_sp58 (*(f32 *)(sp_frame + 0x30))
#define arg_sp5C (*(f32 *)(sp_frame + 0x34))
#define arg_sp60 (*(s32 *)(sp_frame + 0x38))
#define arg_sp64 (*(s32 *)(sp_frame + 0x3C))

    fn_8017B684((s32) arg0, &arg_sp10, &arg_sp14, NULL);
    arg_sp20 = (f32) arg1;
    arg_sp24 = (f32) arg2;
    arg_sp28 = lbl_80388B48;
    arg_sp30 = lbl_80388B34;
    arg_sp34 = lbl_80388B34;
    arg_sp38 = (f32) arg_sp10;
    arg_sp3C = (f32) arg_sp14;
    arg_sp40 = farg1;
    arg_sp44 = farg2;
    arg_sp48 = 0;
    arg_sp4C = 0;
    arg_sp50 = lbl_80388B38;
    arg_sp54 = lbl_80388B38;
    arg_sp58 = lbl_80388B38;
    arg_sp5C = farg0;
    arg_sp60 = 0x01000714;
    if ((u32) lbl_80386008 == 0U) {
        goto block_2;
    }
    arg_sp60 = 0x01000714 | 0x20000;
block_2:
    arg_sp64 = arg0;
    return fn_8016F89C((u32) &arg_sp20);
}
