#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80040C8C(M2C_UNK, void *, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802346F0;
extern "C" u32 lbl_80385FAC;
extern "C" const f32 lbl_803888B8;

    extern M2C_UNK fn_8009ADB8;
extern "C" void fn_8009B27C(u32 arg0) {
    void *temp_r4;
    void *temp_r6;

    fn_80040C8C(arg0 + 0x110, (u8 *)&lbl_802346F0 + 0x5D8, 1, ((s32)0));
    temp_r4 = (u8 *)&lbl_802346F0 + 0x190;
    M2C_FIELD(arg0, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float)) (fn_8009ADB8);
    temp_r6 = (u8 *)&lbl_802346F0 + 0x1CC;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) M2C_FIELD(&lbl_802346F0, f32 *, 0x190);
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) M2C_FIELD(&lbl_802346F0, f32 *, 0x190);
    M2C_FIELD(arg0, f32 *, 0x190) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x194) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802346F0, f32 *, 0x190);
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) M2C_FIELD(&lbl_802346F0, s16 *, 0x1CC);
    M2C_FIELD(arg0, s16 *, 0x1BE) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x1C0) = (s16) M2C_FIELD(temp_r6, s16 *, 4);
    M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(&lbl_802346F0, s16 *, 0x1CC);
    M2C_FIELD(arg0, s16 *, 0x1B8) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x1BA) = (s16) M2C_FIELD(temp_r6, s16 *, 4);
    M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) M2C_FIELD(&lbl_802346F0, s16 *, 0x1CC);
    M2C_FIELD(arg0, s16 *, 0x1B2) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x1B4) = (s16) M2C_FIELD(temp_r6, s16 *, 4);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, s16 *, 0x1C2) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C4) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C6) = 0;
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_803888B8;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
    *((s32 *) &lbl_80385FAC) = arg0;
}
