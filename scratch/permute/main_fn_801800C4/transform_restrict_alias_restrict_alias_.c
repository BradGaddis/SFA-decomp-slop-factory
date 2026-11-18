#include "types.h"

typedef struct S_fn_801800C4_0 {
    u8 pad_000[0x38];
    f32 __attribute__((aligned(16))) f_038;
    f32 f_03C;
} S_fn_801800C4_0;
typedef struct S_fn_801800C4_2 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
    f32 f_024;
    f32 f_028;
    f32 f_02C;
    f32 f_030;
    f32 f_034;
} S_fn_801800C4_2;
extern f64 fn_8015ECBC();
extern void fn_8015E8A8();
extern void fn_8015E904();
extern void fn_8015EC7C();
extern const f32 lbl_8038AE80;
extern const f32 lbl_8038AE84;
extern u8 lbl_802FA2B0[];

s32 fn_801800C4(S_fn_801800C4_0 * __restrict arg0, s32 arg1, S_fn_801800C4_2 * __restrict arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8) {
    S_fn_801800C4_0 *self = arg0;
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    fn_8015E904(&arg_sp30, arg2);
    fn_8015E8A8(&arg_sp20, self, (void *) arg1);
    fn_8015E904(&arg_sp20, &arg_sp20);
    fn_8015EC7C(&arg_sp10, &arg_sp30, &arg_sp20);
    fn_8015E904(&arg_sp10, &arg_sp10);
    fn_8015EC7C(&arg_sp30, &arg_sp20, &arg_sp10);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0) = arg_sp10;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x10) = arg_sp14;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x20) = arg_sp18;
    M2C_FIELD(lbl_802FA2B0, f32 *, 4) = arg_sp30;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x14) = arg_sp34;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x24) = arg_sp38;
    M2C_FIELD(lbl_802FA2B0, f32 *, 8) = arg_sp20;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x18) = arg_sp24;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x28) = arg_sp28;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) = (f32) lbl_8038AE80;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x1C) = (f32) lbl_8038AE80;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x2C) = (f32) lbl_8038AE80;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x30) = (f32) -fn_8015ECBC((s32) &arg_sp10, (s32) self, (s32) lbl_802FA2B0);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x34) = (f32) -fn_8015ECBC((s32) &arg_sp30, (s32) self, (s32) lbl_802FA2B0);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x38) = (f32) -fn_8015ECBC((s32) &arg_sp20, (s32) self, (s32) lbl_802FA2B0);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x3C) = (f32) lbl_8038AE84;
    return (s32) lbl_802FA2B0;
}
