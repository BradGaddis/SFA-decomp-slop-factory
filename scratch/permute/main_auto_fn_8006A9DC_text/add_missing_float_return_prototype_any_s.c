#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_8022A56C;
__declspec(section ".data") extern volatile f32 lbl_802BD0B0;
extern u32 lbl_80385DCC;
extern s32 *lbl_80385DD0;
extern s16 lbl_80385E2C;
extern f32 lbl_80387DE8;
extern f32 lbl_80387DEC;

u32 fn_8006A9DC(u32 arg0, u32 arg1) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))

    s32 var_r27;
    s32 var_r27_2;
    u32 temp_r3;
    u32 var_r3;

    *((s32 *) &var_r3) = arg0;
    if ((s32) var_r3 == 2) {
        goto block_11;
    }
    if ((s32) var_r3 >= 2) {
        goto block_4;
    }
    if ((s32) var_r3 >= 1) {
        goto block_6;
    }
    return var_r3;
block_4:
    if ((s32) var_r3 >= 4) {
        goto block_22;
    }
    goto block_17;
block_6:
    if ((s32) arg1 == 2) {
        goto block_8;
    }
    return var_r3;
block_8:
    if ((s32 *) !lbl_80385DD0) {
        goto block_22;
    }
    var_r3 = (u32) *(M2C_FIELD(lbl_80385DD0, u8 ***, 0) + ((arg1 * 8) + 6));
    if (var_r3 & lbl_80385E2C) {
        goto block_22;
    }
    return fn_80073D24(lbl_80385DCC, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_11:
    if ((s32) arg1 >= 4) {
        goto block_22;
    }
    if ((s32) arg1 >= 1) {
        goto block_14;
    }
    return var_r3;
block_14:
    *((s32 *) &arg_sp18) = lbl_80387DEC;
    *((s32 *) &arg_sp1C) = lbl_80387DEC;
    var_r27 = -1;
    *((s32 *) &arg_sp20) = lbl_80387DEC;
    arg_sp10 = 0;
    arg_sp10 = 0;
    arg_sp14 = 0;
loop_15:
    arg_sp20 = (lbl_8022A56C * (f32) var_r27) + lbl_802BD0B0;
    fn_80014E84((u32) &arg_sp60, (u32) &arg_sp10, 0U, (u32) &arg_sp18);
    temp_r3 = fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp60, lbl_80387DE8);
    var_r27 += 1;
    if (!(var_r27 < 2)) {
        return temp_r3;
    }
        goto loop_15;
block_17:
    if ((s32) arg1 >= 0x11) {
        goto block_22;
    }
    if ((s32) arg1 >= 0) {
        goto block_20;
    }
    return var_r3;
block_20:
    *((s32 *) &arg_sp18) = lbl_80387DEC;
    *((s32 *) &arg_sp1C) = lbl_80387DEC;
    var_r27_2 = -1;
    arg_sp20 = lbl_80387DEC;
    arg_sp10 = 0;
    arg_sp10 = 0;
    arg_sp14 = 0;
loop_21:
    arg_sp20 = (lbl_8022A56C * (f32) var_r27_2) + lbl_802BD0B0;
    fn_800139B8((s32) &arg_sp24, (s32) &arg_sp10, 0, (s32) &arg_sp18);
    /* add `extern f32 fn_8006F414(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8006F414(lbl_80385DCC, arg1, (u32) &arg_sp24, lbl_80387DE8, ((s32)0));
    var_r27_2 += 1;
    if ((var_r27_2 < 2) != 0) {
        goto loop_21;
    }
block_22:
    return var_r3;
}
