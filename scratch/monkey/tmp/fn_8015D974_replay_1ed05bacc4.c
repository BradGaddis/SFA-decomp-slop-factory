#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;

void fn_8015D974(f32 farg0, f32 farg1) {
    u8 sp_frame[56] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f64 *)(sp_frame + 0x30))
#define arg_sp58 (*(f64 *)(sp_frame + 0x38))

    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f13;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f4 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f8 = M2C_FIELD(((u8 *)0), f32 *, 0x14);
    temp_f28 = M2C_FIELD(((u8 *)0), f32 *, 0x34);
    temp_f13 = M2C_FIELD(((u8 *)0), f32 *, 0x24);
    temp_f5 = *((u8 *)0);
    temp_f9 = M2C_FIELD(((u8 *)0), f32 *, 0x10);
    temp_f31 = M2C_FIELD(((u8 *)0), f32 *, 0x20);
    temp_f27 = M2C_FIELD(((u8 *)0), f32 *, 0x30);
    arg_sp50 = (f64) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f5) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f4));
    arg_sp58 = (f64) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f9) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f8));
    temp_f6 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f10 = M2C_FIELD(((u8 *)0), f32 *, 0x18);
    temp_f30 = M2C_FIELD(((u8 *)0), f32 *, 0x28);
    temp_f26 = M2C_FIELD(((u8 *)0), f32 *, 0x38);
    temp_f7 = M2C_FIELD(((u8 *)0), f32 *, 0xC);
    temp_f11 = M2C_FIELD(((u8 *)0), f32 *, 0x1C);
    temp_f29 = M2C_FIELD(((u8 *)0), f32 *, 0x2C);
    temp_f25 = M2C_FIELD(((u8 *)0), f32 *, 0x3C);
    arg_sp10 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * temp_f7) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f6) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f5) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f4)));
    arg_sp20 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * temp_f11) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f10) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f9) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f8)));
    arg_sp30 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * temp_f29) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f30) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f31) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f13)));
    arg_sp40 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * temp_f25) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f26) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f27) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f28)));
    arg_sp14 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * temp_f7) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f6) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f5) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f4)));
    arg_sp24 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * temp_f11) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f10) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f9) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f8)));
    arg_sp34 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * temp_f29) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f30) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f31) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f13)));
    arg_sp44 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * temp_f25) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f26) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f27) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f28)));
    arg_sp18 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * temp_f7) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f6) + (f32) arg_sp50);
    arg_sp28 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * temp_f11) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f10) + (f32) arg_sp58);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f64) arg_sp10;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f64) arg_sp20;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f64) arg_sp30;
    arg_sp38 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * temp_f29) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f30) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f31) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f13)));
    arg_sp1C = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) * temp_f7) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * temp_f6) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) * temp_f5) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f4)));
    arg_sp2C = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) * temp_f11) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * temp_f10) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) * temp_f9) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f8)));
    arg_sp3C = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) * temp_f29) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * temp_f30) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) * temp_f31) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f13)));
    arg_sp48 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * temp_f25) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f26) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f27) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f28)));
    arg_sp4C = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) * temp_f25) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * temp_f26) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) * temp_f27) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f28)));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f64) arg_sp18;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f64) arg_sp28;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f64) arg_sp38;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f64) arg_sp40;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = (f64) arg_sp48;
}
