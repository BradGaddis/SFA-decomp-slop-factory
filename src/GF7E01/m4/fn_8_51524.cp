#include "types.h"

extern "C" void *fn_8_4E378(void *, void *, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *fn_8_4E694(void *, void *);
__declspec(section ".data") extern u8 lbl_8_bss_4C2;
__declspec(section ".data") extern u8 lbl_8_data_2978;

class C { public: u8 pad[0x400]; };

typedef void (C::*PMF)(void *, f32 *, f32 *);

extern "C" void fn_8_51524(void *arg0, void *arg1, void *arg2) {
    f32 a[6];
    f32 b[8];
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    s32 *temp_r29;
    s32 *temp_r6;
    s32 var_r26_2;
    u8 *base;
    u8 *dst;
    PMF *pmfp;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r26;
    void *var_r27;

    base = (u8 *) &lbl_8_data_2978;
    if ((var_r26 = arg2) != NULL) {
        goto block_2;
    }
    var_r26 = arg1;
block_2:
    temp_r6 = M2C_FIELD(arg0, s32 **, 0x20);
    temp_r29 = (s32 *) ((u8 *) M2C_FIELD(temp_r6, void **, 0) + M2C_FIELD(M2C_FIELD(temp_r6, s32 *, 0x20) + ((M2C_FIELD(arg1, s32 *, 8) * 8) + 4), s32 *, 0));
    var_r27 = temp_r29 + 4;
    temp_r3 = fn_8_4E694(arg0, var_r26);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC0);
    temp_f2 = M2C_FIELD(temp_r3, f32 *, 8);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xBC);
    temp_f8 = M2C_FIELD(temp_r3, f32 *, 0);
    a[0] = (temp_f3 * temp_f8) + (temp_f1 * temp_f2);
    temp_f6 = M2C_FIELD(temp_r3, f32 *, 0xC);
    temp_f7 = M2C_FIELD(temp_r3, f32 *, 4);
    a[1] = (temp_f3 * temp_f7) + (temp_f1 * temp_f6);
    temp_f4 = M2C_FIELD(temp_r3, f32 *, 0x14);
    temp_f5 = M2C_FIELD(temp_r3, f32 *, 0x10);
    a[4] = M2C_FIELD(arg0, f32 *, 0xCC) + ((temp_f3 * temp_f5) + (temp_f1 * temp_f4));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC8);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xC4);
    temp_f2 = (temp_f3 * temp_f8) + (temp_f0 * temp_f2);
    a[2] = temp_f2;
    a[3] = (temp_f3 * temp_f7) + (temp_f0 * temp_f6);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xD0);
    a[5] = temp_f1 + ((temp_f3 * temp_f5) + (temp_f0 * temp_f4));
    temp_r3_2 = fn_8_4E378(arg0, var_r26, temp_f1, temp_f2, temp_f3, temp_f4, temp_f5, temp_f6, temp_f7, temp_f8);
    temp_f2 = M2C_FIELD(temp_r3_2, f32 *, 0);
    var_r26_2 = 0;
    b[0] = M2C_FIELD(arg0, f32 *, 0xD4) * temp_f2;
    b[4] = (M2C_FIELD(arg0, f32 *, 0xE4) * temp_f2) + M2C_FIELD(temp_r3_2, f32 *, 0x10);
    temp_f2 = M2C_FIELD(temp_r3_2, f32 *, 4);
    b[1] = M2C_FIELD(arg0, f32 *, 0xD8) * temp_f2;
    b[5] = (M2C_FIELD(arg0, f32 *, 0xE8) * temp_f2) + M2C_FIELD(temp_r3_2, f32 *, 0x14);
    temp_f2 = M2C_FIELD(temp_r3_2, f32 *, 8);
    b[2] = M2C_FIELD(arg0, f32 *, 0xDC) * temp_f2;
    b[6] = (M2C_FIELD(arg0, f32 *, 0xEC) * temp_f2) + M2C_FIELD(temp_r3_2, f32 *, 0x18);
    temp_f2 = M2C_FIELD(temp_r3_2, f32 *, 0xC);
    b[3] = M2C_FIELD(arg0, f32 *, 0xE0) * temp_f2;
    b[7] = (M2C_FIELD(arg0, f32 *, 0xF0) * temp_f2) + M2C_FIELD(temp_r3_2, f32 *, 0x1C);
    dst = base + 0x15C;
    goto loop_6;
block_3:
    if ((s8) lbl_8_bss_4C2 != 0) {
        goto block_5;
    }
    *(s32 *) (base + 0x15C) = *(s32 *) (base + 0x144);
    *(s32 *) (base + 0x160) = *(s32 *) (base + 0x148);
    *(s32 *) (base + 0x164) = *(s32 *) (base + 0x14C);
    *(s32 *) (dst + 0xC) = *(s32 *) (base + 0x150);
    *(s32 *) (dst + 0x10) = *(s32 *) (base + 0x154);
    *(s32 *) (dst + 0x14) = *(s32 *) (base + 0x158);
    lbl_8_bss_4C2 = 1;
block_5:
    pmfp = (PMF *) (base + 0x15C + (*(s32 *) var_r27) * 12);
    (((C *) arg0)->*(*pmfp))(var_r27, a, b);
    var_r26_2 += 1;
    var_r27 = (void *) (*M2C_FIELD(arg0, s32 **, 0x20) + M2C_FIELD(var_r27, s32 *, 4));
loop_6:
    if (var_r26_2 < (s32) *temp_r29) {
        goto block_3;
    }
    return;
}
