#include "types.h"

extern void fn_11_1F88();
__declspec(section ".data") extern f32 lbl_11_rodata_398;
__declspec(section ".data") extern const f32 lbl_11_rodata_39C;
__declspec(section ".data") extern f32 lbl_11_rodata_3A0;
__declspec(section ".data") extern f32 lbl_11_rodata_3A4;
__declspec(section ".data") extern f32 lbl_11_rodata_3A8;
extern M2C_UNK lbl_802B2900;

void fn_11_18A4(void *arg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    u32 temp_r3;
    u32 temp_ret;
    u8 *temp_r30;
    u8 *temp_r4;

    if ((s32) M2C_FIELD(arg0, u16 *, 8) >= (s32) M2C_FIELD(arg0, s32 *, 0x3C)) {
        goto block_7;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x38) <= 0) {
        goto block_7;
    }
    temp_r4 = M2C_FIELD(arg0, void **, 0x44);
    M2C_FIELD(temp_r4, M2C_UNK (**)(f32 *, void *), 8)(&arg_sp10, temp_r4);
    temp_r30 = M2C_FIELD(arg0, void **, 0x44);
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x1A0);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 == 0) {
        goto block_6;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x8000);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
    M2C_FIELD(temp_r3, s16 *, 0xDE) = 0x96;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x5ED;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_1F88);
    M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_11_rodata_398;
    M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_11_rodata_39C;
    M2C_FIELD(temp_r3, f32 *, 0x80) = arg_sp10;
    M2C_FIELD(temp_r3, f32 *, 0x84) = arg_sp14;
    M2C_FIELD(temp_r3, f32 *, 0x88) = arg_sp18;
    M2C_FIELD(temp_r3, f32 *, 0x110) = arg_sp10;
    M2C_FIELD(temp_r3, f32 *, 0x114) = arg_sp14;
    M2C_FIELD(temp_r3, f32 *, 0x118) = arg_sp18;
    M2C_FIELD(temp_r3, s32 *, 0x100) = 0;
    fn_80020BC4(temp_r3 + 0x140);
    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_11_rodata_3A0;
    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_11_rodata_3A4;
    M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_11_rodata_3A8;
    M2C_FIELD(temp_r3, s32 *, 0x178) = 0x1000;
    M2C_FIELD(temp_r3, s32 *, 0x17C) = -0x1000;
    M2C_FIELD(temp_r3, s32 *, 0x190) = (s32) M2C_FIELD(temp_r30, s32 *, 0xC);
    M2C_FIELD(temp_r3, s32 *, 0x194) = (s32) M2C_FIELD(temp_r30, s32 *, 0x10);
block_6:
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) - 1);
block_7:
    return;
}
