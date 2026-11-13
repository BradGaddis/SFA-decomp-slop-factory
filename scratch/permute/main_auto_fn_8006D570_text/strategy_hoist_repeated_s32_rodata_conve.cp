#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B8C60;
__declspec(section ".data") extern M2C_UNK lbl_802BCFE0;
extern "C" void *lbl_80385DD0;
extern "C" s32 lbl_80385DE4;
extern "C" const f32 lbl_80387DF0;
extern "C" const f32 lbl_80387EE4;
extern "C" const f32 lbl_80387F34;
extern "C" f32 lbl_80387F38;
extern "C" f32 lbl_80387F3C;

extern "C" void fn_8006D570(void) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r27;
    void *temp_r30;
    void *temp_r31;
    u8 *phi_r30;
    s32 phi_r26;
    s32 phi_r28;

    if ((void *) lbl_80385DD0 != NULL) {
        temp_r31 = M2C_FIELD(lbl_80385DD0, void **, 8);
        temp_r30 = M2C_FIELD(temp_r31, void **, 0xA64);
        phi_r30 = (unsigned char *) (temp_r30);
        phi_r26 = (s32) ((u8 *)&lbl_802B8C60 + (M2C_FIELD(&lbl_802BCFE0, s16 *, 0x6E) * 0x30));
        if (temp_r30 != NULL) {
            *((s32 *) &temp_f30) = lbl_80387F34;
            temp_f31 = lbl_80387F38;
            temp_f26 = lbl_80387DF0;
            temp_f27 = lbl_80387EE4;
            temp_f28 = lbl_80387F3C;
            phi_r28 = 0;
loop_4:
            if (phi_r28 < (s16) M2C_FIELD(temp_r31, s16 *, 0xA62)) {
                temp_f2 = M2C_FIELD(phi_r30, f32 *, 0);
                sp10 = temp_f2;
                temp_f0 = M2C_FIELD(phi_r30, f32 *, 4);
                sp14 = temp_f0;
                temp_f1 = M2C_FIELD(phi_r30, f32 *, 8);
                sp18 = temp_f1;
                sp8 = 0;
                spA = 0;
                spC = 0;
                temp_r27 = (s32) ((temp_f30 * temp_f2) + (temp_f31 * temp_f1)) + (a = (s32) lbl_80385DE4;   /* once, before the first call that uses it */ >> 1);
                sp14 = (temp_f27 * (temp_f26 + fn_8015F068(temp_r27))) + temp_f0;
                sp8 = (s16) ((temp_f28 * fn_8015F068(temp_r27 + 0x2000)) + (f32) sp8);
                spC = (s16) ((temp_f28 * fn_8015EFD0(temp_r27 + 0x2000)) + (f32) spC);
                fn_800139B8(phi_r26, (s32) &sp8, 2, (s32) &sp10);
                phi_r28 += 1;
                phi_r30 += 0xC;
                phi_r26 += 0x30;
                goto loop_4;
            }
        }
    }
}
