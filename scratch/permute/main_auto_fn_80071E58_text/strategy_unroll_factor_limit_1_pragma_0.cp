#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80071F6C();
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B8A00;
extern "C" f32 lbl_80385B00;
extern "C" s16 lbl_80385DC8;
extern "C" s32 lbl_80385DD0;
extern "C" f32 lbl_80385DD4;
extern "C" f32 lbl_80385DD8;
extern "C" f32 lbl_80385DDC;
extern "C" f32 lbl_80385DE0;
extern "C" s16 lbl_80385E2C;
extern "C" s16 lbl_80385E2E;
extern "C" s32 lbl_80385E40;
extern "C" s32 lbl_80385E44;
extern "C" u32 lbl_80385E48;
extern "C" s32 lbl_80385E4C;
extern "C" s32 lbl_80385E50;
extern "C" s32 lbl_80385E54;
extern "C" s32 lbl_80385E58;
extern "C" const f32 lbl_80387DE8;
extern "C" const f32 lbl_80387DEC;
extern "C" f32 lbl_80387E80;
extern "C" f32 lbl_80387FC8;

extern "C" void fn_80071E58(f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f3;
    void *temp_r4;
    void *temp_r5;
    void *temp_r6;

    temp_r5 = (u8 *)&lbl_802B8A00 + 0x4680;
    temp_r4 = (u8 *)&lbl_802B8A00 + 0x46A0;
    temp_f3 = lbl_80387FC8 * lbl_80385B00;
    temp_r6 = (u8 *)&lbl_802B8A00 + 0x4660;
    M2C_FIELD(&lbl_802B8A00, f32 *, 0x4660) = temp_f3;
    M2C_FIELD(&lbl_802B8A00, f32 *, 0x4680) = (f32) lbl_80387DEC;
    M2C_FIELD(&lbl_802B8A00, s16 *, 0x46A0) = 0;
    M2C_FIELD(temp_r6, f32 *, 4) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 4) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 2) = 0;
    M2C_FIELD(temp_r6, f32 *, 8) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 8) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 4) = 0;
    M2C_FIELD(temp_r6, f32 *, 0xC) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 0xC) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 6) = 0;
    M2C_FIELD(temp_r6, f32 *, 0x10) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 0x10) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 8) = 0;
    M2C_FIELD(temp_r6, f32 *, 0x14) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 0x14) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 0xA) = 0;
    M2C_FIELD(temp_r6, f32 *, 0x18) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 0x18) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 0xC) = 0;
    M2C_FIELD(temp_r6, f32 *, 0x1C) = temp_f3;
    M2C_FIELD(temp_r5, f32 *, 0x1C) = (f32) lbl_80387DEC;
    M2C_FIELD(temp_r4, s16 *, 0xE) = 0;
    lbl_80385DD4 = temp_f3;
    lbl_80385DD8 = lbl_80387DEC;
    lbl_80385E2C = 0;
    lbl_80385E2E = 0;
    lbl_80385DE0 = lbl_80387DE8;
    lbl_80385E44 = 2;
    lbl_80385DC8 = 0;
    lbl_80385DDC = lbl_80387E80;
    lbl_80385E40 = 0;
    if ((u32) lbl_80385E48 == 0) {
        lbl_80385E48 = fn_8015FFD4(0x18000);
    }
    lbl_80385E54 = 0;
    lbl_80385E58 = 0x18000;
    lbl_80385E4C = 0;
    lbl_80385E50 = 0;
    lbl_80385DD0 = 0;
    fn_80071F6C();
}
