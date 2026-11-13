#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0F0;
extern volatile f32 lbl_803868F0;
extern volatile f32 lbl_803868F4;
extern f32 lbl_8038AED0;
extern f32 lbl_8038AED4;
extern const f32 lbl_8038AED8;

u32 fn_80180D0C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))

    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 temp_f6;

    temp_f4 = M2C_FIELD(((u8 *)0), f32 *, 0x2C);
    temp_f3 = -farg0;
    temp_f2 = -farg1;
    temp_f5 = M2C_FIELD(((u8 *)0), f32 *, 0x20);
    temp_f31 = lbl_8038AED0 * temp_f4;
    temp_f30 = M2C_FIELD(((u8 *)0), f32 *, 0x24);
    temp_f6 = *((u8 *)0);
    temp_f4_2 = temp_f30 - temp_f4;
    temp_f29 = M2C_FIELD(((u8 *)0), f32 *, 0x14);
    lbl_803868F4 = temp_f3;
    lbl_803868F0 = temp_f2;
    temp_f28 = (temp_f5 - temp_f31) / temp_f6;
    arg_sp10 = lbl_8038AED4;
    arg_sp14 = lbl_8038AED8;
    arg_sp18 = (temp_f5 - temp_f4) / temp_f6;
    arg_sp1C = lbl_8038AED8;
    temp_f27 = temp_f4_2 / temp_f29;
    fn_8015EE30(lbl_8038AED4, temp_f2, temp_f3, temp_f4_2);
    temp_f3_2 = arg_sp18;
    temp_f4_3 = arg_sp14;
    temp_f2_2 = arg_sp1C;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0) = arg_sp10;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x10) = temp_f4_3;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x20) = temp_f3_2;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x30) = temp_f2_2;
    arg_sp10 = lbl_8038AED8;
    arg_sp14 = lbl_8038AED4;
    arg_sp18 = temp_f27;
    arg_sp1C = lbl_8038AED8;
    fn_8015EE30(lbl_8038AED8, temp_f2_2, temp_f3_2, temp_f4_3);
    temp_f4_4 = arg_sp18;
    temp_f3_3 = arg_sp1C;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 4) = arg_sp10;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x14) = arg_sp14;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x24) = temp_f4_4;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x34) = temp_f3_3;
    arg_sp10 = lbl_8038AED0;
    arg_sp14 = lbl_8038AED8;
    arg_sp18 = -temp_f28;
    arg_sp1C = lbl_8038AED8;
    fn_8015EE30(lbl_8038AED8, lbl_8038AED0, temp_f3_3, temp_f4_4);
    temp_f3_4 = arg_sp1C;
    temp_f4_5 = arg_sp18;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 8) = arg_sp10;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x18) = arg_sp14;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x28) = temp_f4_5;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x38) = temp_f3_4;
    arg_sp10 = lbl_8038AED8;
    arg_sp14 = lbl_8038AED0;
    arg_sp18 = -((temp_f30 - temp_f31) / temp_f29);
    arg_sp1C = lbl_8038AED8;
    fn_8015EE30(lbl_8038AED0, lbl_8038AED8, temp_f3_4, temp_f4_5);
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0xC) = arg_sp10;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x1C) = arg_sp14;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x2C) = arg_sp18;
    M2C_FIELD(&lbl_802FA0F0, f32 *, 0x3C) = arg_sp1C;
    return (u32) &lbl_802FA0F0;
}
