#include "types.h"


extern "C" void fn_8015CE60(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *unksp68;
    u8 *unksp60;
    u8 *unksp58;
    u8 sp_frame[320] __attribute__((aligned(16)));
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
#define arg_sp70 (*(f64 *)(sp_frame + 0x50))

    f32 temp_f0;
    f32 __attribute__((aligned(16))) temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f14;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f17;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f9;

    temp_f9 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f15 = M2C_FIELD(((u8 *)0), f32 *, 0x18);
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 0x10);
    temp_f12 = M2C_FIELD(((u8 *)0), f32 *, 0x14);
    temp_f11 = M2C_FIELD(((u8 *)0), f32 *, 0x14);
    temp_f28 = M2C_FIELD(((u8 *)0), f32 *, 0x24);
    temp_f24 = M2C_FIELD(((u8 *)0), f32 *, 0x34);
    temp_f18 = M2C_FIELD(((u8 *)0), f32 *, 0x1C);
    temp_f29 = *((u8 *)0);
    temp_f14 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f10 = M2C_FIELD(((u8 *)0), f32 *, 0x10);
    temp_f2 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f16 = *((u8 *)0);
    temp_f27 = M2C_FIELD(((u8 *)0), f32 *, 0x20);
    arg_sp50 = (f64) ((temp_f14 * temp_f29) + (temp_f15 * temp_f9));
    temp_f23 = M2C_FIELD(((u8 *)0), f32 *, 0x30);
    temp_f17 = M2C_FIELD(((u8 *)0), f32 *, 0xC);
    unksp58 = (unsigned char *)(u32) ((f64) ((temp_f14 * temp_f10) + (temp_f15 * temp_f12)));
    unksp60 = (unsigned char *)(u32) ((f64) ((temp_f14 * temp_f27) + (temp_f15 * temp_f28)));
    temp_f0_2 = M2C_FIELD(((u8 *)0), f32 *, 0x20);
    temp_f12_2 = M2C_FIELD(((u8 *)0), f32 *, 8);
    arg_sp70 = (f64) ((temp_f17 * temp_f10) + (temp_f18 * temp_f12));
    temp_f31 = M2C_FIELD(((u8 *)0), f32 *, 0x18);
    unksp68 = (unsigned char *)(u32) ((f64) ((temp_f17 * temp_f29) + (temp_f18 * temp_f9)));
    temp_f26 = M2C_FIELD(((u8 *)0), f32 *, 0x28);
    temp_f22 = M2C_FIELD(((u8 *)0), f32 *, 0x38);
    temp_f1 = M2C_FIELD(((u8 *)0), f32 *, 0x24);
    temp_f20 = M2C_FIELD(((u8 *)0), f32 *, 0x28);
    temp_f16_2 = M2C_FIELD(((u8 *)0), f32 *, 0x2C);
    temp_f11_2 = M2C_FIELD(((u8 *)0), f32 *, 0x30);
    temp_f30 = M2C_FIELD(((u8 *)0), f32 *, 0x1C);
    temp_f25 = M2C_FIELD(((u8 *)0), f32 *, 0x2C);
    temp_f29_2 = M2C_FIELD(((u8 *)0), f32 *, 0x34);
    temp_f21 = M2C_FIELD(((u8 *)0), f32 *, 0x3C);
    temp_f13 = M2C_FIELD(((u8 *)0), f32 *, 0xC);
    temp_f19 = M2C_FIELD(((u8 *)0), f32 *, 0x38);
    arg_sp20 = (temp_f11_2 * temp_f30) + ((temp_f0_2 * temp_f31) + ((temp_f16 * temp_f10) + (temp_f0 * temp_f12)));
    temp_f15_2 = M2C_FIELD(((u8 *)0), f32 *, 0x3C);
    arg_sp30 = (temp_f11_2 * temp_f25) + ((temp_f0_2 * temp_f26) + ((temp_f16 * temp_f27) + (temp_f0 * temp_f28)));
    arg_sp40 = (temp_f11_2 * temp_f21) + ((temp_f0_2 * temp_f22) + ((temp_f16 * temp_f23) + (temp_f0 * temp_f24)));
    arg_sp10 = (temp_f11_2 * temp_f13) + ((temp_f0_2 * temp_f12_2) + ((temp_f16 * temp_f29) + (temp_f0 * temp_f9)));
    arg_sp14 = (temp_f29_2 * temp_f13) + ((temp_f1 * temp_f12_2) + ((temp_f2 * temp_f29) + (temp_f11 * temp_f9)));
  arg_sp34 = (temp_f29_2 * temp_f25) + ((temp_f1 * temp_f26) + ((temp_f2 * temp_f27) + (temp_f11 * temp_f28)));
     arg_sp24 = (temp_f29_2 * temp_f30) + ((temp_f1 * temp_f31) + ((temp_f2 * temp_f10) + (temp_f11 * temp_f12)));
    arg_sp44 = (temp_f29_2 * temp_f21) + ((temp_f1 * temp_f22) + ((temp_f2 * temp_f23) + (temp_f11 * temp_f24)));
    arg_sp18 = (temp_f19 * temp_f13) + ((temp_f20 * temp_f12_2) + (f32) arg_sp50);
    arg_sp28 = (temp_f19 * temp_f30) + ((temp_f20 * temp_f31) + (f32)(u32) unksp58);
    arg_sp38 = (temp_f19 * temp_f25) + ((temp_f20 * temp_f26) + (f32)(u32) unksp60);
    arg_sp48 = (temp_f19 * temp_f21) + ((temp_f20 * temp_f22) + ((temp_f14 * temp_f23) + (temp_f15 * temp_f24)));
    arg_sp1C = (temp_f15_2 * temp_f13) + ((temp_f16_2 * temp_f12_2) + (f32)(u32) unksp68);
    arg_sp2C = (temp_f15_2 * temp_f30) + ((temp_f16_2 * temp_f31) + (f32) arg_sp70);
    *((u8 *)0) = (f64) arg_sp10;
    M2C_FIELD(((u8 *)0), f64 *, 8) = (f64) arg_sp18;
    M2C_FIELD(((u8 *)0), f64 *, 0x10) = (f64) arg_sp20;
    M2C_FIELD(((u8 *)0), f64 *, 0x18) = (f64) arg_sp28;
    arg_sp3C = (temp_f15_2 * temp_f25) + ((temp_f16_2 * temp_f26) + ((temp_f17 * temp_f27) + (temp_f18 * temp_f28)));
    M2C_FIELD(((u8 *)0), f64 *, 0x20) = (f64) arg_sp30;
    arg_sp4C = (temp_f15_2 * temp_f21) + ((temp_f16_2 * temp_f22) + ((temp_f17 * temp_f23) + (temp_f18 * temp_f24)));
    M2C_FIELD(((u8 *)0), f64 *, 0x28) = (f64) arg_sp38;
    M2C_FIELD(((u8 *)0), f64 *, 0x30) = (f64) arg_sp40;
    M2C_FIELD(((u8 *)0), f64 *, 0x38) = (f64) arg_sp48;
}
