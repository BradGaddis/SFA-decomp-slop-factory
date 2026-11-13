#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80388F70;
extern f32 lbl_80388F78;

u32 fn_800B1274(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *sp;
    u32 b0;
    u8 sp_frame[232] __attribute__((aligned(16)));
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

    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f1_2;

    temp_f29 = M2C_FIELD(sp, f32 *, 8);
    temp_f30 = M2C_FIELD(sp, f32 *, 0xC);
    temp_f31 = M2C_FIELD(sp, f32 *, 0x10);
    if (farg3 < lbl_80388F78) {
        goto block_2;
    }
    if (!(farg4 < lbl_80388F78)) {
        goto block_3;
    }
block_2:
    fn_8017B684(arg0 + 0x10000000, &arg_sp14, &arg_sp10, NULL);
block_3:
    *((s32 *) &arg_sp20) = farg0;
    arg_sp24 = farg1;
    arg_sp28 = farg2;
    arg_sp30 = farg5;
    arg_sp34 = farg6;
    if (!(farg3 < lbl_80388F78)) {
        goto block_5;
    }
    var_f1 = (f32) arg_sp14;
    goto block_6;
block_5:
    var_f1 = farg3;
block_6:
    arg_sp38 = var_f1;
    if (!(farg4 < lbl_80388F78)) {
        goto block_8;
    }
    var_f1_2 = (f32) arg_sp10;
    goto block_9;
block_8:
    var_f1_2 = farg4;
block_9:
    arg_sp3C = var_f1_2;
    arg_sp40 = lbl_80388F70;
    arg_sp44 = lbl_80388F70;
    arg_sp48 = 0;
    arg_sp4C = arg1;
    arg_sp50 = farg7;
    arg_sp54 = temp_f29;
    arg_sp58 = temp_f30;
    arg_sp5C = temp_f31;
    arg_sp60 = 0x01020214;
    arg_sp64 = arg0 + 0x10000000;
    fn_80177900(0x80000001U);
    fn_8016F89C((u32) &arg_sp20);
    return fn_80177900(0x80000001U);
}
