#include "types.h"

extern M2C_UNK fn_12_5648();                /* extern */
__declspec(section ".data") extern const f32 lbl_12_rodata_2CC;
__declspec(section ".data") extern f32 lbl_12_rodata_2DC;
__declspec(section ".data") extern f32 lbl_12_rodata_2E0;
extern M2C_UNK lbl_80223470;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_4114(void *arg0, u32 arg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    s32 temp_r3;
    s32 temp_r3_2;
    u32 *temp_r4;
    u8 temp_r4_2;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD((u32) arg0, u32 *, 0x368) != (u32) temp_r4) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x36C) == (u32) *temp_r4) {
        goto block_5;
    }
block_2:
    if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        goto block_4;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
block_4:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_5:
    if (!(((u8) M2C_FIELD(arg0, u8 *, 0xB1) >> 2U) & 1)) {
        goto block_9;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((temp_r3 < 0) != 0) {
        goto block_11;
    }
    temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x378);
    if ((s8) temp_r4_2 == (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
        goto block_11;
    }
    fn_800679D4((u32) temp_r3, (u32) (s8) temp_r4_2, arg2);
    goto block_11;
block_9:
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((temp_r3_2 < 0) != 0) {
        goto block_11;
    }
    fn_80067A14((u32) temp_r3_2, (u32) temp_r4, arg2);
block_11:
    fn_12_5648(arg0, 8);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x378) != (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
        goto block_13;
    }
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((lbl_12_rodata_2DC * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x90));
    fn_8015E8DC(&arg_sp10, &lbl_80223470, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + arg_sp10);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + arg_sp14);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + arg_sp18);
    M2C_FIELD(arg0, s32 *, 0x150) = (s32) ((lbl_12_rodata_2E0 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x150));
    M2C_FIELD(arg0, s32 *, 0x154) = (s32) ((lbl_12_rodata_2CC * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x154));
block_13:
    return;
}
