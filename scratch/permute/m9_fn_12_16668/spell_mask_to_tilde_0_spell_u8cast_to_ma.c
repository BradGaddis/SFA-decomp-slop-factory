#include "types.h"

M2C_UNK fn_80106FBC(f32 *);                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_A00;
__declspec(section ".data") extern const f32 lbl_12_rodata_A0C;
__declspec(section ".data") extern const f32 lbl_12_rodata_A10;
__declspec(section ".data") extern f32 lbl_12_rodata_A14;
__declspec(section ".data") extern f32 lbl_12_rodata_A18;
__declspec(section ".data") extern f32 lbl_12_rodata_A1C;
__declspec(section ".data") extern f32 lbl_12_rodata_A20;
__declspec(section ".data") extern f32 lbl_12_rodata_A24;
__declspec(section ".data") extern f32 lbl_12_rodata_A28;
__declspec(section ".data") extern f32 lbl_12_rodata_A2C;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385B04;

    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
void fn_12_16668(u8 const *arg0, void *arg1, void *arg_sp0, s32 arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28) {
    u8 temp_r0;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(arg0, s16 *, 0x100) = 0x9000;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    fn_80123974((s32) (arg0 + 0x120), arg0 + 0x90, (s32) M2C_FIELD(arg0, u8 *, 0xAC));
    arg_sp10 = M2C_FIELD(&lbl_12_rodata_A00, s32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_12_rodata_A00, s32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_12_rodata_A00, s32 *, 8);
    fn_80011B58((u32) (arg0 + 0x160), (u32) (arg0 + 0x120), (u32) &arg_sp10);
    M2C_FIELD(arg0, u8 *, 0x294) = (u8) (((M2C_FIELD & 0xFF)(arg1, u8 *, 0x30) >> 6U) & 3);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x294) != 0) {
        M2C_FIELD(arg0, u8 *, 0x295) = (u8) ((u16) M2C_FIELD(arg1, u8 *, 0x30) >> 4U);
        M2C_FIELD(arg0, u8 *, 0x297) = 0U;
        M2C_FIELD(arg0, f32 *, 0x298) = (f32) lbl_12_rodata_A0C;
        M2C_FIELD(arg0, u32 *, 0x29C) = fn_80108CD8((u32) M2C_FIELD(arg0, u8 *, 0x295), (u32) M2C_FIELD(arg0, u8 *, 0x297));
        M2C_FIELD(arg0, s8 *, 0x296) = fn_80108DA4((u32) M2C_FIELD(arg0, u8 *, 0x295));
        if ((u32) M2C_FIELD(arg0, u32 *, 0x29C) == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
    }
    M2C_FIELD(arg0, s32 *, 0xA8) = 0x5D6;
    fn_8001F4C0(arg0, 0x1770);
    M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) lbl_12_rodata_A0C;
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_12_rodata_A0C;
    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) lbl_12_rodata_A10;
    M2C_FIELD(arg0, s32 *, 0x2A4) = 0;
    M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A14;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
        M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_12_rodata_A18;
    } else {
        M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_12_rodata_A1C;
    }
    fn_80106FBC(&arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x210) = arg_sp20;
    M2C_FIELD(arg0, f32 *, 0x214) = arg_sp24;
    M2C_FIELD(arg0, f32 *, 0x218) = arg_sp28;
    M2C_FIELD(arg0, f32 *, 0x2A0) = (f32) lbl_12_rodata_A20;
    M2C_FIELD(arg0, s32 *, 0x2CC) = 0;
    M2C_FIELD(arg0, f32 *, 0x2D0) = M2C_BITWISE(f32, fn_8003C92C((u32) &lbl_12_rodata_A24, lbl_12_rodata_A0C, lbl_12_rodata_A24));
    M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) lbl_12_rodata_A14;
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_12_rodata_A28;
    M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) lbl_12_rodata_A14;
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x300) = 0;
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (lbl_12_rodata_A2C * (f32) lbl_80385B04);
    M2C_FIELD(arg0, s32 *, 0x308) = 0;
    M2C_FIELD(arg0, s32 *, 0x318) = 0;
    M2C_FIELD(arg0, s32 *, 0x314) = 0;
    M2C_FIELD(arg0, s32 *, 0x310) = 0;
    M2C_FIELD(arg0, s32 *, 0x320) = 0;
    M2C_FIELD(arg0, s32 *, 0x324) = 0;
    M2C_FIELD(arg0, s32 *, 0x328) = 0x200;
    M2C_FIELD(arg0, s32 *, 0x330) = 0;
    M2C_FIELD(arg0, s32 *, 0x334) = 0;
    M2C_FIELD(arg0, s32 *, 0x338) = 0;
    M2C_FIELD(arg0, s32 *, 0x340) = 0;
    M2C_FIELD(arg0, s32 *, 0x344) = 0;
    M2C_FIELD(arg0, s32 *, 0x348) = 0;
    M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) lbl_12_rodata_A14;
    temp_r0 = M2C_FIELD(arg1, u8 *, 0x32);
    if (temp_r0 != 0) {
        M2C_FIELD(arg0, s16 *, 0xE4) = (s16) (temp_r0 * 0x64);
    } else {
        M2C_FIELD(arg0, s16 *, 0xE4) = 8;
    }
    M2C_FIELD(arg0, u8 *, 0x294) = (u8) (((u8) M2C_FIELD(arg1, u8 *, 0x30) >> 6U) & 3);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x294) != 0) {
        M2C_FIELD(arg0, u8 *, 0x295) = (u8) ((u16) M2C_FIELD(arg1, u8 *, 0x30) >> 4U);
        M2C_FIELD(arg0, u8 *, 0x297) = 0U;
        M2C_FIELD(arg0, f32 *, 0x298) = (f32) lbl_12_rodata_A0C;
        M2C_FIELD(arg0, u32 *, 0x29C) = fn_80108CD8((u32) M2C_FIELD(arg0, u8 *, 0x295), (u32) M2C_FIELD(arg0, u8 *, 0x297));
        M2C_FIELD(arg0, s8 *, 0x296) = fn_80108DA4((u32) M2C_FIELD(arg0, u8 *, 0x295));
        if ((u32) M2C_FIELD(arg0, u32 *, 0x29C) == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
    }
    fn_80094AB0(M2C_FIELD(arg0, u32 *, 0x150), 6U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
}
