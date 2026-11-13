#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;
extern f32 lbl_8038724C;

void fn_8002BDA0(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    u32 temp_ret;
    u32 temp_ret_2;
    u8 *temp_r3;
    u8 *temp_r3_2;

    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) (M2C_FIELD(arg0, f32 *, 0xFC) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0xFC) < lbl_803871EC)) {
        goto block_2;
    }
    fn_800D31D8(arg0 + 0x12C, 1, ((s32)0));
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x17U, arg0 + 0x80, 0U, 0U, 1U, lbl_80387200);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_2:
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) -((lbl_8038724C * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xF4));
    fn_8015E8DC(&arg_sp20, arg0 + 0xF0, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp28);
    fn_8015D1C4();
    temp_ret = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x120), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret_2 = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x124), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D660(M2C_FIELD(arg0, u32 *, 0x128), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3 = (unsigned char *) (arg0 + 0x110);
    fn_8015EAE8(temp_r3, temp_r3);
    temp_r3_2 = (unsigned char *) (arg0 + 0x100);
    fn_8015EAE8(temp_r3_2, temp_r3_2);
    return;
}
