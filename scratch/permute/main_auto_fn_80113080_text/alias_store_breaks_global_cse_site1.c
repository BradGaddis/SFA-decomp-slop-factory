#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A480;

void fn_80113080(u32 arg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xC))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x20))

    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + M2C_FIELD(arg0, f32 *, 0x50));
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) + M2C_FIELD(arg0, f32 *, 0x54));
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + M2C_FIELD(arg0, f32 *, 0x58));
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x64) < M2C_FIELD(arg0, f32 *, 0x60))) {
        goto block_3;
    }
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (M2C_FIELD(arg0, f32 *, 0x6C) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x6C) > M2C_FIELD(arg0, f32 *, 0x68))) {
        goto block_4;
    }
    fn_800F964C(arg0 + 0x40, (u32) &arg_sp30, M2C_FIELD(arg0, f32 *, 0x70), M2C_FIELD(arg0, f32 *, 0x74));
    fn_800D335C((u32) &arg_sp20, 0U, 0U, M2C_FIELD(arg0, u32 *, 0x5C), (u32) &arg_sp30, 0U, 0U, 1U, M2C_FIELD(arg0, f32 *, 0x78));
    arg_sp18 = arg_sp20;
    *((s32 *) &arg_sp1C) = arg_sp24;
    arg_sp28 = arg_sp20;
    arg_sp2C = arg_sp24;
    fn_800D23DC(&arg_sp18);
    arg_sp10 = arg_sp28;
    arg_sp14 = arg_sp2C;
    fn_800D2044(&arg_sp10, 1);
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_8038A480;
    return;
block_3:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_4:
    return;
}
