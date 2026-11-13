#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern M2C_UNK fn_800C25B8();                       /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_918;
__declspec(section ".data") extern f32 lbl_11_rodata_924;
__declspec(section ".data") extern f32 lbl_11_rodata_92C;
__declspec(section ".data") extern f32 lbl_11_rodata_930;
__declspec(section ".data") extern f32 lbl_11_rodata_938;
__declspec(section ".data") extern f32 lbl_11_rodata_93C;
__declspec(section ".data") extern f32 lbl_11_rodata_940;
__declspec(section ".data") extern f32 lbl_11_rodata_944;
__declspec(section ".data") extern f32 lbl_11_rodata_948;
__declspec(section ".data") extern f32 lbl_11_rodata_94C;

void fn_11_ABDC(u8 *arg0) {
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xC))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp34 (*(s32 *)(sp_frame + 0x24))
#define arg_sp38 (*(s32 *)(sp_frame + 0x28))
#define arg_sp3C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x30))
#define arg_sp44 (*(s32 *)(sp_frame + 0x34))
#define arg_sp48 (*(M2C_UNK *)(sp_frame + 0x38))
#define arg_sp50 (*(s32 *)(sp_frame + 0x40))
#define arg_sp54 (*(s32 *)(sp_frame + 0x44))
#define arg_sp58 (*(s32 *)(sp_frame + 0x48))
#define arg_sp5C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x50))
#define arg_sp64 (*(s32 *)(sp_frame + 0x54))
#define arg_sp68 (*(s16 *)(sp_frame + 0x58))
#define arg_sp6C (*(u16 *)(sp_frame + 0x5C))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp80 (*(f32 *)(sp_frame + 0x70))
#define arg_sp84 (*(f32 *)(sp_frame + 0x74))
#define arg_sp88 (*(f32 *)(sp_frame + 0x78))

    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r0;
    s32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 *, 0x12C);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x144) == temp_r3) {
        goto block_13;
    }
    M2C_FIELD(arg0, s32 *, 0x144) = temp_r3;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x12C);
    if (temp_r0 == -2) {
        goto block_8;
    }
    if (temp_r0 >= -2) {
        goto block_4;
    }
    if (temp_r0 >= -3) {
        goto block_12;
    }
block_4:
    arg_sp88 = lbl_11_rodata_930;
    arg_sp80 = lbl_11_rodata_92C;
    arg_sp84 = lbl_11_rodata_92C;
    arg_sp60 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp64 = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D2A50(&arg_sp60, (s32) &arg_sp80);
    arg_sp58 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp5C = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D27A8(&arg_sp58);
    arg_sp50 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp54 = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D1780((u32) &arg_sp50, 0xFFU, 0xFFU, 0xFFU, 0xFFU, -1U);
    temp_f1 = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 7);
    if (lbl_11_rodata_92C == temp_f1) {
        goto block_6;
    }
    M2C_FIELD(arg0, f32 *, 0x18C) = temp_f1;
    goto block_7;
block_6:
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (M2C_FIELD(arg0, f32 *, 0x18C) * lbl_11_rodata_938);
block_7:
    fn_8015E904(&arg_sp70, arg0 + 0x170);
    fn_8015E8DC(arg0 + 0x170, &arg_sp70, M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp88 = lbl_11_rodata_93C;
    arg_sp88 = lbl_11_rodata_92C;
    fn_8015E874(&arg_sp80, arg0 + 0x80, &arg_sp80);
    fn_800D335C((u32) &arg_sp48, 0U, 0U, 0x233U, (u32) &arg_sp80, 0U, 0U, 1U, lbl_11_rodata_924);
    fn_800C25B8(0x4E8);
    return;
block_8:
    arg_sp88 = lbl_11_rodata_940;
    arg_sp80 = lbl_11_rodata_92C;
    arg_sp84 = lbl_11_rodata_92C;
    arg_sp40 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp44 = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D2A50(&arg_sp40, (s32) &arg_sp80);
    arg_sp38 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp3C = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D27A8(&arg_sp38);
    arg_sp30 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp34 = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D1780((u32) &arg_sp30, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
    temp_f1_2 = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 6);
    if (lbl_11_rodata_92C == temp_f1_2) {
        goto block_10;
    }
    M2C_FIELD(arg0, f32 *, 0x18C) = temp_f1_2;
    goto block_11;
block_10:
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (M2C_FIELD(arg0, f32 *, 0x18C) * lbl_11_rodata_938);
block_11:
    fn_8015E904(&arg_sp70, arg0 + 0x170);
    fn_8015E8DC(arg0 + 0x170, &arg_sp70, M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp88 = lbl_11_rodata_944;
    arg_sp88 = lbl_11_rodata_92C;
    fn_8015E874(&arg_sp80, arg0 + 0x80, &arg_sp80);
    fn_800D335C((u32) &arg_sp28, 0U, 0U, 0x233U, (u32) &arg_sp80, 0U, 0U, 1U, lbl_11_rodata_924);
    fn_800C25B8(0x4E7);
    return;
block_12:
    arg_sp68 = 0;
    arg_sp6C = 0;
    arg_sp68 = -0x8000;
    arg_sp80 = lbl_11_rodata_92C;
    arg_sp84 = lbl_11_rodata_92C;
    arg_sp88 = lbl_11_rodata_948;
    fn_800D335C((u32) &arg_sp20, 0U, (u32) arg0, 0xDBU, (u32) &arg_sp80, (u32) &arg_sp68, 0U, 1U, lbl_11_rodata_94C);
    M2C_FIELD(arg0, s32 *, 0x13C) = arg_sp20;
    M2C_FIELD(arg0, s32 *, 0x140) = arg_sp24;
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp1C = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D1780((u32) &arg_sp18, 0xFFU, 0xFFU, 0xFFU, 0x40U, -1U);
    arg_sp10 = M2C_FIELD(arg0, s32 *, 0x13C);
    arg_sp14 = M2C_FIELD(arg0, s32 *, 0x140);
    fn_800D2EF8(&arg_sp10, (s32) (arg0 + 0x40));
    fn_800911D4(0x70U, (u32) (arg0 + 0x80), 0U, (u32) arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_918, lbl_11_rodata_92C);
block_13:
    return;
}
