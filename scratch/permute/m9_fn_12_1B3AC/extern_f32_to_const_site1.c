#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_rodata_AE0;
__declspec(section ".data") extern const f32 lbl_12_rodata_B00;
__declspec(section ".data") extern f32 lbl_12_rodata_B04;
__declspec(section ".data") extern const f32 lbl_12_rodata_B08;
extern M2C_UNK lbl_802B2900;

void fn_12_1B3AC(u8 const *arg0, void *arg1) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f31;
    s32 var_r29;
    s8 var_r0;
    s8 var_r0_2;
    u32 temp_r0;

    M2C_FIELD(arg0, s16 *, 0x100) = 0x9000;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x160) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x164) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x168) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    fn_80123974((s32) (arg0 + 0x120), (s32) (arg0 + 0x90), (s32) M2C_FIELD(arg0, u8 *, 0xAC));
    M2C_FIELD(arg0, s32 *, 0x264) = 0;
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) lbl_12_rodata_B00;
    M2C_FIELD(arg0, u8 *, 0x258) = (u8) (((u8) M2C_FIELD(arg1, u8 *, 0x30) >> 6U) & 3);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x258) == 0) {
        goto block_3;
    }
    M2C_FIELD(arg0, u8 *, 0x259) = (u8) ((u16) M2C_FIELD(arg1, u8 *, 0x30) >> 4U);
    M2C_FIELD(arg0, u8 *, 0x25B) = 0U;
    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_12_rodata_B04;
    M2C_FIELD(arg0, void **, 0x260) = (void *) (fn_80108CD8((s32) M2C_FIELD(arg0, u8 *, 0x259), (s32) M2C_FIELD(arg0, u8 *, 0x25B)));
    M2C_FIELD(arg0, s8 *, 0x25A) = fn_80108DA4((s32) M2C_FIELD(arg0, u8 *, 0x259));
    if ((void *) M2C_FIELD(arg0, void **, 0x260) != NULL) {
        goto block_3;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_3:
    fn_800159AC(arg0 + 0x1E0, arg0 + 0x40);
    fn_80067D2C(0x19DU, (u32) arg0, 0U, (u32) (arg0 + 0x1E0), 0x1011U);
    arg_sp10 = M2C_FIELD(&lbl_12_rodata_AE0, s32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_12_rodata_AE0, s32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_12_rodata_AE0, f32 *, 8);
    temp_r0 = M2C_FIELD(arg1, u8 *, 0x31) & 0xF;
    if (temp_r0 != 1) {
        goto block_5;
    }
    var_r0 = 0x12;
    goto block_8;
block_5:
    if (temp_r0 != 2) {
        goto block_7;
    }
    var_r0 = 0x11;
    goto block_8;
block_7:
    var_r0 = -1;
block_8:
    temp_f31 = lbl_12_rodata_B08;
    var_r29 = 0;
loop_9:
    var_r0_2 = -1;
    if (var_r29 & 1) {
        goto block_11;
    }
    var_r0_2 = var_r0;
block_11:
    fn_8011E7C4((u32) arg0, (u32) &arg_sp10, (u32) (arg0 + 0x90), 2U, (u32) var_r0_2);
    var_r29 += 1;
    arg_sp18 *= temp_f31;
    if ((var_r29 < 2) != 0) {
        goto loop_9;
    }
    return;
}
