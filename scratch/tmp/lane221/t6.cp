#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" void fn_8001F928(u8 *, u8 *, u8 *);
extern "C" s32 fn_8001FA30(u8 *, u8 *, u8 *);
extern "C" s32 fn_8001FB80(u8 *, u8 *, u8 *);
extern "C" s32 fn_80024BB0(u8 *, s32);

__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_80223CE8;
extern "C" const f32 lbl_80386EF8;
extern "C" const f32 lbl_80386F04;
extern "C" u8 lbl_80385C90;

typedef s32 (*Fn3)(u8 *, u8 *, u8 *);

extern "C" u32 fn_8001FBCC(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    u16 temp_r3;
    u16 temp_r3_2;
    u32 temp_r31;

    temp_r31 = arg0 + 0xC0;
    M2C_FIELD(arg0, Fn3 *, 0x24) = (Fn3) (fn_8001FB80);
    M2C_FIELD(arg0, Fn3 *, 0x2C) = (Fn3) (fn_8001FA30);
    M2C_FIELD(arg0, s8 *, 4) = 4;
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
    M2C_FIELD(arg0, s16 *, 0xE4) = 1;
    M2C_FIELD(arg0, s16 *, 0xDE) = lbl_80385C90 ? 2 : 2;
    M2C_FIELD(arg0, s16 *, 0xE0) = 1;
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_80386F04;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_80386EF8;
    M2C_FIELD(arg0, s16 *, 0xDC) = -1;
    if ((s32) arg1 <= 0) {
        goto block_3;
    }
    if ((s32) arg1 >= 0xD8) {
        goto block_3;
    }
    fn_80024BB0((u8 *) temp_r31, (s32) arg1);
    M2C_FIELD(arg0, void **, 0xC0) = (void *) ((u8 *) &lbl_80223CE8 + (arg1 << 5));
    M2C_FIELD(temp_r31, s16 *, 8) = 0x100;
    temp_r3 = M2C_FIELD(arg0, u16 *, 6) | 2;
    M2C_FIELD(arg0, u16 *, 6) = temp_r3;
    M2C_FIELD(temp_r31, Fn3 *, 4) = (Fn3) (fn_8001F928);
    return (u32) temp_r3;
block_3:
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD;
    M2C_FIELD(arg0, u16 *, 6) = temp_r3_2;
    M2C_FIELD(temp_r31, Fn3 *, 4) = (Fn3) (fn_8001F928);
    return (u32) temp_r3_2;
}
