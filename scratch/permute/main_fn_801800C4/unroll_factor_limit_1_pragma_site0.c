#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern const f32 lbl_8038AE80;
extern const f32 lbl_8038AE84;

void fn_801800C4(u32 arg0, u32 arg1, u32 arg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    fn_8015E904(&arg_sp30, (void *) arg2);
    fn_8015E8A8(&arg_sp20, (void *) arg0, (void *) arg1);
    fn_8015E904(&arg_sp20, &arg_sp20);
    fn_8015EC7C(&arg_sp10, &arg_sp30, &arg_sp20);
    fn_8015E904(&arg_sp10, &arg_sp10);
    fn_8015EC7C(&arg_sp30, &arg_sp20, &arg_sp10);
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0) = arg_sp10;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10) = arg_sp14;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20) = arg_sp18;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 4) = arg_sp30;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14) = arg_sp34;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24) = arg_sp38;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 8) = arg_sp20;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18) = arg_sp24;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28) = arg_sp28;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0xC) = (f32) lbl_8038AE80;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x1C) = (f32) lbl_8038AE80;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x2C) = (f32) lbl_8038AE80;
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) = (f32) -fn_8015ECBC(&arg_sp10, (void *) arg0);
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) = (f32) -fn_8015ECBC(&arg_sp30, (void *) arg0);
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) = (f32) -fn_8015ECBC(&arg_sp20, (void *) arg0);
    M2C_FIELD(&lbl_802FA2B0, f32 *, 0x3C) = (f32) lbl_8038AE84;
}
