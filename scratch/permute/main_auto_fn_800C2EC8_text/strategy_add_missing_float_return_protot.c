#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025A4A8;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern void *lbl_80386138;
extern const f32 lbl_80389140;
extern const f32 lbl_80389144;
extern const f32 lbl_80389148;
extern f32 lbl_8038914C;
extern f32 lbl_80389150;
extern const f32 lbl_80389154;

void fn_800C2EC8(u32 arg0, u32 arg1) {
    u8 sp_frame[36] __attribute__((aligned(16)));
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
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))

    f32 var_f1;
    f32 var_f5;
    s32 temp_r4;
    u16 temp_r5;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_3;
    u32 var_r4;
    u8 *temp_ret_2;
    u8 *var_r3;

    fn_801775E4();
    arg_sp20 = lbl_80389144;
    arg_sp18 = lbl_80389140;
    arg_sp24 = lbl_80389144;
    arg_sp10 = lbl_80389144;
    temp_r4 = M2C_FIELD(lbl_80386138, s32 *, 0x58) * 0x14;
    if ((u32) M2C_FIELD(((u8 *)&lbl_8025A4A8 + temp_r4), u32 *, 4) == 0U) {
        goto block_2;
    }
    var_f5 = lbl_80389148;
    goto block_3;
block_2:
    var_f5 = lbl_8038914C;
block_3:
    var_f1 = lbl_80389140;
    temp_r5 = M2C_FIELD(((u8 *)&lbl_8025A4A8 + temp_r4), u16 *, 0xA);
  arg_sp60 = 0x43300000;
     arg_sp64 = (s32) temp_r5;
    arg_sp28 = lbl_80389154;
    arg_sp2C = lbl_80389150;
    arg_sp50 = 0x01020014;
    arg_sp30 = var_f1;
    arg_sp34 = var_f1;
    arg_sp14 = (lbl_80389150 - (f32) temp_r5) * var_f5;
    arg_sp38 = 0;
    arg_sp3C = 0;
    arg_sp40 = var_f1;
    arg_sp44 = var_f1;
    arg_sp48 = var_f1;
    if ((u32) M2C_FIELD(lbl_80386138, u32 *, 0x80) == 0U) {
        goto block_5;
    }
    var_f1 -= M2C_FIELD(lbl_80386138, f32 *, 0x70);
block_5:
    arg_sp4C = var_f1;
    arg_sp54 = fn_80195A1C();
    fn_8016F89C((u32) &arg_sp10);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x69) == 0) {
        goto block_15;
    }
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0xAC), 0);
    fn_800A90E0(((s32)0));
    temp_ret = fn_800A8E6C(0, 0x17C);
    temp_r3 = temp_ret;
    temp_r4_2 = (u32) (u64) temp_ret;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x80) == 0U) {
        goto block_8;
    }
    goto block_9;
block_8:
block_9:
    fn_800A8E04((s32) temp_r3, (s32) temp_r4_2, ((s32)0), ((s32)0));
    if ((u32) M2C_FIELD(arg0, u32 *, 0x80) == 0U) {
        goto block_11;
    }
    goto block_12;
block_11:
block_12:
    fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8DF0(((s32)0), ((s32)0));
    fn_800A8D94(-1, 0);
    temp_r30 = (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU;
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0xAC), 1);
  var_r3 = temp_ret_2;
     temp_ret_2 = (unsigned char *) (fn_800A9010(((s32)0), (s8) M2C_FIELD(arg0, u8 *, 0x69) - 1, (s32) temp_r30));
    var_r4 = (u32) (u64) temp_ret_2;
    if (!var_r3) {
        goto block_14;
    }
    /* add `extern f32 fn_800A7D78(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_3 = fn_800A7D78(0x280U, (u32) var_r3, 2U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0));
    var_r3 = (unsigned char *) (temp_ret_3);
    var_r4 = (u32) (u64) temp_ret_3;
block_14:
    fn_800A8E04((s32) var_r3, (s32) var_r4, ((s32)0), ((s32)0));
    fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_15:
    fn_80177604();
    return;
}
