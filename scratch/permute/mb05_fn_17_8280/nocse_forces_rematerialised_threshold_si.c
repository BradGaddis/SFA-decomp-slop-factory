#include "types.h"

extern f32 fn_80011CCC();                    /* extern */
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_12C;
__declspec(section ".data") extern const f32 lbl_17_rodata_14C;
__declspec(section ".data") extern f32 lbl_17_rodata_150;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_17_8280(u8 const *arg0) {
    u8 sp_frame[92] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))

    s32 temp_r0;
    s32 temp_r3;

    arg_sp40 = 0;
    arg_sp44 = -1;
    fn_8015D214(M2C_FIELD(arg0, u8 **, 0x38) + 0x40);
    fn_8015D974(fn_80011CCC(&arg_sp60, M2C_FIELD(arg0, u8 **, 0x38) + 0x1C8), ((s32)0));
    fn_8015D25C(arg0 + 0x50);
    fn_8015D214(M2C_FIELD(arg0, u8 **, 0x38) + 0x40);
    fn_8015D974(fn_80011CCC(&arg_sp60, M2C_FIELD(arg0, u8 **, 0x38) + 0x228), ((s32)0));
    fn_8015D25C(arg0 + 0x90);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_16;
    }
    if (temp_r0 >= 1) {
        goto block_18;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_7;
    }
    return;
block_7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x3C) <= 0) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x40) != lbl_17_rodata_C0) {
        goto block_18;
    }
    if ((s32) (M2C_FIELD(arg0, s32 *, 0x3C) & 3) != 3) {
        goto block_11;
    }
    fn_80091E9C(0x38U, 0U, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0);
block_11:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x3C);
    if (temp_r3 >= 6) {
        goto block_13;
    }
    arg_sp4C = lbl_17_rodata_C0;
    *((s32 *) &arg_sp50) = lbl_17_rodata_C0;
    arg_sp48 = lbl_17_rodata_10C * (f32) temp_r3;
    fn_800D335C((u32) &arg_sp38, (u32) &arg_sp40, (u32) arg0, 0x18U, (u32) &arg_sp48, 0U, 0U, 1U, lbl_17_rodata_12C);
    arg_sp30 = arg_sp40;
    arg_sp34 = arg_sp44;
    fn_800D2EF8(&arg_sp30, (s32) (arg0 + 0x50));
    goto block_14;
block_13:
    arg_sp4C = lbl_17_rodata_C0;
    arg_sp50 = lbl_17_rodata_C0;
    arg_sp48 = lbl_17_rodata_10C * (f32) (temp_r3 - 6);
    fn_800D335C((u32) &arg_sp28, (u32) &arg_sp40, (u32) arg0, 0x18U, (u32) &arg_sp48, 0U, 0U, 1U, lbl_17_rodata_12C);
    arg_sp20 = arg_sp40;
    arg_sp24 = arg_sp44;
    fn_800D2EF8(&arg_sp20, (s32) (arg0 + 0x90));
block_14:
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + lbl_17_rodata_150);
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) - 1);
    return;
block_15:
  arg_sp48 = lbl_17_rodata_14C;
     arg_sp4C = lbl_17_rodata_C0;
    arg_sp50 = lbl_17_rodata_C0;
    fn_800D335C((u32) &arg_sp18, (u32) &arg_sp40, (u32) arg0, 0x19U, (u32) &arg_sp48, 0U, 0U, 1U, lbl_17_rodata_10C);
    arg_sp10 = arg_sp40;
    arg_sp14 = arg_sp44;
    fn_800D2EF8(&arg_sp10, (s32) (arg0 + 0x50));
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_17_rodata_C8;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_16:
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x40) != lbl_17_rodata_C0) {
        goto block_18;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s8 *, 0x2D3) = 1;
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_18:
    return;
}
