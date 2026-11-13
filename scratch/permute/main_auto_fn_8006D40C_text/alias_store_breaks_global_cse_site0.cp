#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80089F7C();

__declspec(section ".data") extern M2C_UNK lbl_8022A2D0;
__declspec(section ".data") extern f32 lbl_802BD0B0;
__declspec(section ".data") extern s16 lbl_802BD0D8;
extern "C" s32 lbl_80385AFC;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_80387E08;
extern "C" const f32 lbl_80387E48;
extern "C" const f32 lbl_80387E7C;
extern "C" const f32 lbl_80387F30;

extern "C" u32 fn_8006D40C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u16 s0;
    f32 temp_f1;
    f32 temp_f7;
    s16 temp_r3;
    s16 temp_r3_2;
    s32 temp_ctr;
    f32 *phi_r6;
    f32 *phi_r7;
    f32 *phi_r8;
    f32 *phi_r9;
    s16 *phi_r10;
    s16 *phi_r5;
    s32 phi_ctr;
    u32 phi_r3;

    temp_f7 = lbl_80387E08 * fn_80089F7C() * (lbl_80387E48 * lbl_80385B00);
    temp_r3 = (s16) ((lbl_80387E08 * ((f32) lbl_80385AFC * lbl_80387F30)) + (f32) M2C_FIELD(&lbl_802BD0D8, s16 *, 2));
    M2C_FIELD(&lbl_802BD0D8, s16 *, 0) = (s16) -((lbl_80387E08 * ((f32) lbl_80385AFC * lbl_80387E7C)) - (f32) M2C_FIELD(&lbl_802BD0D8, s16 *, 0));
    M2C_FIELD(&lbl_802BD0D8, s16 *, 2) = temp_r3;
    phi_r6 = (float *) ((u8 *)&lbl_8022A2D0 + 0x1B4);
    phi_r7 = &lbl_802BD0B0;
    phi_r8 = (float *) ((u8 *)&lbl_8022A2D0 + 0x180);
    phi_r9 = (float *) ((u8 *)&lbl_8022A2D0 + 0x194);
    phi_r10 = &lbl_802BD0D8;
    phi_r5 = (short *) ((u8 *)&lbl_8022A2D0 + 0x1A8);
    phi_ctr = 5;
    phi_r3 = (u32) temp_r3;
    do {
        *phi_r7 += temp_f7 * *phi_r6;
        temp_f1 = *phi_r7;
        ((s32)0);
        if (temp_f1 == *phi_r8) {
            temp_r3_2 = *phi_r10;
            *phi_r7 = temp_f1 + *phi_r9;
            *phi_r10 = temp_r3_2 + *phi_r5;
            phi_r3 = (u32) temp_r3_2;
            phi_r3 = (u32) temp_r3_2;
        }
        temp_ctr = phi_ctr - 1;
        phi_r6 += 4;
        phi_r7 += 4;
        phi_r8 += 4;
        phi_r9 += 4;
        phi_r10 += 2;
        phi_r5 += 2;
        *((s32 *) &phi_ctr) = temp_ctr;
    } while (temp_ctr != 0);
    return phi_r3;
}
