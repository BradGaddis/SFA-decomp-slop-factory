#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BF78;
__declspec(section ".data") extern s32 lbl_80298308;
__declspec(section ".data") extern M2C_UNK lbl_80380860;

u32 fn_801E7858(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 temp_ctr;
    s32 temp_r0;
    s32 phi_r5;
    f32 *phi_r7;
    f32 *phi_r8;
    s32 phi_ctr;
    f32 *phi_r10;
    f32 *phi_r6;
    f32 *phi_r9;

    M2C_FIELD(&lbl_80380860, s32 *, 0x1420) = (s32) lbl_80298308;
    phi_r5 = 0;
    phi_r7 = (float *) ((u8 *)&lbl_80380860 + 0xC04);
    phi_r8 = (float *) ((u8 *)&lbl_80380860 + 0x804);
    phi_r6 = (float *) ((u8 *)&lbl_80380860 + 0x1020);
    phi_r9 = (float *) ((u8 *)&lbl_80380860 + 4);
    phi_r10 = (float *) ((u8 *)&lbl_80380860 + 0x404);
    phi_ctr = 0x100;
    do {
        temp_r0 = phi_r5 - 0x80;
        *phi_r7 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r0;
        *phi_r8 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r0;
        *phi_r6 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x84) * (f32) (phi_r5 - 0x10);
        *phi_r9 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r0;
        *phi_r10 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r0;
        temp_ctr = phi_ctr - 1;
        phi_r5 += 1;
        phi_r7 += 4;
        phi_r8 += 4;
        phi_r6 += 4;
        phi_r9 += 4;
        phi_r10 += 4;
        *((s32 *) &phi_ctr) = temp_ctr;
    } while (temp_ctr != 0);
    return 0x43300000U;
}
