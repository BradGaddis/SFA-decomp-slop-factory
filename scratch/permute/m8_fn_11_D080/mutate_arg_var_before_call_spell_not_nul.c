#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u16 fn_11_38B9C(); /* extern */
extern f32 fn_11_3C9B4();                        /* extern */
extern s32 fn_11_3D880();                           /* extern */
extern void fn_11_D238();
extern void fn_11_D300();
extern void fn_11_D3A8();
__declspec(section ".data") extern const f32 lbl_11_rodata_9D8;
__declspec(section ".data") extern f32 lbl_11_rodata_9DC;
__declspec(section ".data") extern f32 lbl_11_rodata_9E0;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_802B2900;

u32 fn_11_D080(s32 arg0, u32 arg1) {
    u8 sp_frame[12] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f1;
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 == NULL) {
        goto block_7;
    }
    temp_f1 = fn_11_3C9B4(arg1, &arg_sp10);
    M2C_FIELD(temp_r3, u32 *, 0x180) = arg1;
    fn_8002010C(temp_r3, 4U, temp_f1, ((s32)0));
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x8000);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x180) != 0U) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x5F3;
    goto block_4;
block_3:
    M2C_FIELD(temp_r3, s32 *, 0xA8) = fn_11_3D880(1);
block_4:
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_D3A8);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_11_D238);
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_D300);
    M2C_FIELD(temp_r3, f32 *, 0x80) = arg_sp10;
    M2C_FIELD(temp_r3, f32 *, 0x84) = arg_sp14;
    M2C_FIELD(temp_r3, f32 *, 0x88) = arg_sp18;
    M2C_FIELD(temp_r3, f32 *, 0x110) = arg_sp10;
    M2C_FIELD(temp_r3, f32 *, 0x114) = arg_sp14;
    M2C_FIELD(temp_r3, f32 *, 0x118) = arg_sp18;
    M2C_FIELD(temp_r3, s32 *, 0x100) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_11_rodata_9D8;
    M2C_FIELD(temp_r3, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) lbl_11_rodata_9DC;
    M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_11_rodata_9E0;
    M2C_FIELD(temp_r3, s32 *, 0x150) = 0x400;
    M2C_FIELD(temp_r3, s32 *, 0x154) = 0x10;
    fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, u32 *, 0x180), &lbl_11_rodata_9E0, &lbl_11_rodata_9DC, &lbl_80223480, lbl_11_rodata_9DC));
    fn_8001F4C0((void *) temp_r3, 0x7D0);
    M2C_FIELD(temp_r3, s16 *, 0xF4) = 2;
block_7:
    return temp_r3;
}
