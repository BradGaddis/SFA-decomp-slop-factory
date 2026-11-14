#include "types.h"

extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80387620;
extern f32 lbl_80387628;
extern f32 lbl_8038762C;

u32 fn_80042504(u32 arg0) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(M2C_UNK *)(sp_frame + 0x6C))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f3;
    f32 var_f3_2;
    s32 temp_r6;
    s32 var_r3;
    u32 var_r30;
    u8 *temp_r7;

    var_r3 = fn_80040EE0((void *) arg0);
    if ((u32) var_r3 == 0U) {
        goto block_17;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x7C) != 0) {
        goto block_12;
    }
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 0) <= 0x900) {
        goto block_7;
    }
    var_f3 = lbl_8038762C;
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) ((lbl_80387628 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2E4));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x2E4);
    if (!(temp_f0 > var_f3)) {
        goto block_5;
    }
    goto block_6;
block_5:
    *((s32 *) &var_f3) = temp_f0;
block_6:
    M2C_FIELD(arg0, f32 *, 0x2E4) = var_f3;
    goto block_11;
block_7:
    var_f3_2 = lbl_80387620;
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_80387628 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x2E4);
    if (!(var_f3_2 > temp_f0_2)) {
        goto block_9;
    }
    goto block_10;
block_9:
    var_f3_2 = temp_f0_2;
block_10:
    M2C_FIELD(arg0, f32 *, 0x2E4) = var_f3_2;
block_11:
    M2C_FIELD(arg0, f32 *, 0x134) = fn_8003C180(1);
    M2C_FIELD(arg0, s32 *, 0x140) = fn_8003BF68((s32) M2C_FIELD(arg0, s16 *, 0x2E0), (s32) M2C_FIELD(arg0, s16 *, 0x2E2), 1);
block_12:
    fn_80040BC0(arg0 + 0x110, 1);
    fn_8004059C(arg0 + 0x17C, 0U);
    fn_8004059C(M2C_FIELD(arg0, u8 **, 0x2E8) + 0x38, 0U);
    temp_r7 = M2C_FIELD(arg0, void **, 0x88);
    arg_sp10 = (s16) ((s16) -M2C_FIELD(temp_r7, s32 *, 0) >> 1);
  arg_sp10 = M2C_FIELD(temp_r7, s32 *, 4) + 0x8000;
     arg_sp14 = 0;
    fn_8001295C((s32) &arg_spB0, (s32) &arg_sp10, 4);
    fn_80012900((s32) &arg_sp8C, &arg_sp10, 4);
    fn_800131C4(&arg_sp54, arg0 + 0x110, &arg_spB0);
    fn_8003C754(&arg_sp60, arg0 + 0x11C);
    fn_800131C4(&arg_sp48, &arg_sp60, &arg_spB0);
    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 0) + arg_sp54);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 4) + arg_sp58);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 8) + arg_sp5C);
    arg_sp80 = M2C_FIELD(arg0, f32 *, 0x2C4) + arg_sp48;
    arg_sp84 = M2C_FIELD(arg0, f32 *, 0x2C8) + arg_sp4C;
    arg_sp88 = M2C_FIELD(arg0, f32 *, 0x2CC) + arg_sp50;
    fn_800131C4(&arg_sp3C, arg0 + 0x2B8, &arg_sp8C);
    fn_800131C4(&arg_sp30, arg0 + 0x2C4, &arg_sp8C);
    fn_80040898((u32) &arg_sp30, (u32) &arg_sp3C, (u32) &arg_sp30, arg0 + 0x17C);
    fn_800131C4(arg0 + 0x2B8, &arg_sp30, &arg_spB0);
    var_r30 = 1U;
    if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E8), u32 *, 0x38) == 0U) {
        goto block_14;
    }
    var_r30 = 0U;
block_14:
    fn_800131C4(&arg_sp24, arg0 + 0x40, &arg_sp8C);
    fn_800131C4(&arg_sp18, &arg_sp80, &arg_sp8C);
    fn_80040898((u32) &arg_sp18, (u32) &arg_sp24, (u32) &arg_sp18, (u32) (M2C_FIELD(arg0, u8 **, 0x2E8) + 0x38));
    fn_800131C4(arg0 + 0x40, &arg_sp18, &arg_spB0);
    fn_80040D80((u32) &arg_sp70);
    if (var_r30 == 0U) {
        goto block_16;
    }
    M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) (M2C_FIELD(arg0, s32 *, 0x2D4) + (s16) (M2C_FIELD(arg0, s32 *, 0x2D0) - arg_sp74));
block_16:
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x2D4);
    M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) (temp_r6 - ((s32) ((temp_r6 >> 6) * lbl_80385AFC) >> 8));
    M2C_FIELD(arg0, s32 *, 0x2D0) = arg_sp74;
    M2C_FIELD(arg0, s32 *, 0x50) = arg_sp70;
    M2C_FIELD(arg0, s32 *, 0x54) = arg_sp74;
    M2C_FIELD(arg0, s32 *, 0x58) = (s32) ((s32) -M2C_FIELD(arg0, s32 *, 0x2D4) >> 2);
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
    /* add `extern f32 fn_80040028(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_80040028(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80040028(arg0, 0U);
block_17:
    return (u32) var_r3;
}
