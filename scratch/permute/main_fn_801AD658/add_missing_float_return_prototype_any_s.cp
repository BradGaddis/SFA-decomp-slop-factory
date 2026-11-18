#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801ADC44(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801AE05C(void *);
extern "C" M2C_UNK fn_801AE064(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801AE098(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801AE0CC(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801AE698(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801E7964(M2C_UNK);
extern "C" M2C_UNK fn_801E7B8C(M2C_UNK, M2C_UNK);

typedef struct {
    u8 __attribute__((aligned(16))) f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
    u8 f0E;
    u8 f0F;
    u8 pad_10[0xDC];
    u8 fEC;
    u8 fED;
    u8 fEE;
    u8 fEF;
    u8 fF0;
    u8 fF1;
    u8 fF2;
    u8 fF3;
    u8 fF4;
    u8 fF5;
    u8 fF6;
    u8 fF7;
    u8 fF8;
    u8 fF9;
    u8 fFA;
    u8 fFB;
    u8 fFC;
    u8 fFD;
    u8 fFE;
    u8 fFF;
} CObj;

__declspec(section ".data") extern volatile f32 lbl_80219C98;
__declspec(section ".data") extern M2C_UNK lbl_80219CA8;

extern "C" void fn_801AD658(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u16 s0;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_ret;
    u32 b0;
    s32 var_ctr_2;
    s32 var_r31;
    s32 var_r4;
    s8 *var_r5;
    void *temp_r11;
    s32 var_ctr;

    var_f1 = farg0;
    var_r31 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x3C);
    if (temp_r0 != 0x64) {
        goto block_2;
    }
    var_r31 = 0;
    goto block_20;
block_2:
    if (temp_r0 != (s32) arg2) {
        goto block_20;
    }
    if ((s32) arg2 >= 0xB) {
        goto block_12;
    }
    if ((s32) arg2 == 2) {
        goto block_17;
    }
    if ((s32) arg2 >= 2) {
        goto block_9;
    }
    if ((s32) arg2 == 0) {
        goto block_20;
    }
    if ((s32) arg2 >= 0) {
        goto block_19;
    }
    goto block_20;
block_9:
    if ((s32) arg2 >= 6) {
        goto block_20;
    }
    if ((s32) arg2 >= 4) {
        goto block_19;
    }
    goto block_20;
block_12:
    if ((s32) arg2 >= 0x17) {
        goto block_15;
    }
    if ((s32) arg2 >= 0x15) {
        goto block_19;
    }
    goto block_20;
block_15:
    if ((s32) arg2 == 0x64) {
        goto block_20;
    }
    goto block_20;
block_17:
    /* add `extern f32 fn_801AE05C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801AE05C(M2C_FIELD(arg0, void **, 0x34));
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret == 1) {
        goto block_20;
    }
    var_r31 = 0;
    goto block_20;
block_19:
    var_r31 = 0;
block_20:
    if (var_r31 != 1) {
        goto block_55;
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) arg2;
    if ((s32) arg2 == 0xB) {
        goto block_39;
    }
    if ((s32) arg2 >= 0xB) {
        goto block_31;
    }
    if ((s32) arg2 == 3) {
        goto block_54;
    }
    if ((s32) arg2 >= 3) {
        goto block_28;
    }
    if ((s32) arg2 == 1) {
        goto block_45;
    }
    if ((s32) arg2 >= 1) {
        goto block_40;
    }
    goto block_54;
block_28:
    if ((s32) arg2 == 5) {
        goto block_42;
    }
    if ((s32) arg2 >= 5) {
        goto block_54;
    }
    goto block_41;
block_31:
    if ((s32) arg2 == 0x16) {
        goto block_44;
    }
    if ((s32) arg2 >= 0x16) {
        goto block_37;
    }
    if ((s32) arg2 == 0xD) {
        goto block_39;
    }
    if ((s32) arg2 < 0xD) {
        goto block_54;
    }
    if ((s32) arg2 >= 0x15) {
        goto block_43;
    }
    goto block_54;
block_37:
    if ((s32) arg2 == 0x64) {
        goto block_54;
    }
    goto block_54;
block_39:
    fn_801AE698(M2C_FIELD(arg0, u32 *, 0x28), (u32) M2C_FIELD(arg1, s32 *, 0x4C), (u32) M2C_FIELD(arg0, s32 *, 0x40));
    return;
block_40:
    fn_801AE0CC(M2C_FIELD(arg0, void **, 0x34), M2C_FIELD(arg1, s32 *, 0x4C), M2C_FIELD(arg0, s32 *, 0x40));
    return;
block_41:
    fn_801AE098( (M2C_UNK)((s32) M2C_FIELD(arg0, void **, 0x34)) , M2C_FIELD(arg1, s32 *, 0x4C), M2C_FIELD(arg0, s32 *, 0x40));
    return;
block_42:
    fn_801AE064(M2C_FIELD(arg0, void **, 0x34), M2C_FIELD(arg1, s32 *, 0x4C), M2C_FIELD(arg0, s32 *, 0x40));
    return;
block_43:
    fn_801E7964((u32) M2C_FIELD(arg0, s32 *, 0x40));
    return;
block_44:
    fn_801E7B8C((u32) M2C_FIELD(arg0, s32 *, 0x40), var_f1);
    return;
block_45:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x40);
    if (0xF < 0) {
        goto block_47;
    }
    ((CObj *)(temp_r3))->f00 = 0;
    ((CObj *)(temp_r3))->f01 = 0;
    ((CObj *)(temp_r3))->f02 = 0;
    ((CObj *)(temp_r3))->f03 = 0;
    ((CObj *)(temp_r3))->f04 = 0;
    ((CObj *)(temp_r3))->f05 = 0;
    ((CObj *)(temp_r3))->f06 = 0;
    ((CObj *)(temp_r3))->f07 = 0;
    ((CObj *)(temp_r3))->f08 = 0;
    ((CObj *)(temp_r3))->f09 = 0;
    ((CObj *)(temp_r3))->f0A = 0;
    ((CObj *)(temp_r3))->f0B = 0;
    ((CObj *)(temp_r3))->f0C = 0;
    ((CObj *)(temp_r3))->f0D = 0;
    ((CObj *)(temp_r3))->f0E = 0;
    ((CObj *)(temp_r3))->f0F = 0;
block_47:
    var_r4 = 0x10;
    if (!(0x10 <= 0xEB)) {
        goto block_52;
    }
    var_ctr = 0x1B;
loop_49:
    temp_r5 = var_r4 - 0xC;
    temp_r0_2 = var_r4 - 0xD;
    temp_r0_3 = var_r4 - 0xB;
    temp_r11 = (void *) (temp_r3 + var_r4);
    temp_f4 = lbl_80219C98 * (f32) (var_r4 - 0x10);
    temp_r0_4 = var_r4 - 0xA;
    temp_f4_2 = lbl_80219C98 * (f32) (var_r4 - 0xF);
    temp_r0_5 = var_r4 - 9;
    temp_f3 = (f32) (var_r4 - 0xE);
    var_r4 += 8;
    M2C_FIELD(temp_r11, s8 *, 0) = (s8) temp_f4;
    M2C_FIELD(temp_r11, s8 *, 1) = (s8) temp_f4_2;
    M2C_FIELD(temp_r11, s8 *, 2) = (s8) (lbl_80219C98 * temp_f3);
    M2C_FIELD(temp_r11, s8 *, 3) = (s8) (lbl_80219C98 * (f32) temp_r0_2);
    M2C_FIELD(temp_r11, s8 *, 4) = (s8) (lbl_80219C98 * (f32) temp_r5);
    M2C_FIELD(temp_r11, s8 *, 5) = (s8) (lbl_80219C98 * (f32) temp_r0_3);
    M2C_FIELD(temp_r11, s8 *, 6) = (s8) (lbl_80219C98 * (f32) temp_r0_4);
    M2C_FIELD(temp_r11, s8 *, 7) = (s8) (lbl_80219C98 * (f32) temp_r0_5);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_49;
    }
    var_r5 = (signed char *) (temp_r3 + var_r4);
    var_ctr_2 = 0xEC - var_r4;
    if (var_r4 > 0xEB) {
        goto block_52;
    }
loop_51:
    temp_r0_6 = var_r4 - 0x10;
    var_r4 += 1;
    *var_r5 = (s8) (lbl_80219C98 * (f32) temp_r0_6);
    var_r5 += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_51;
    }
block_52:
    if (0xEC > 0xFF) {
        goto block_55;
    }
    ((CObj *)(temp_r3))->fEC = 0xFF;
    ((CObj *)(temp_r3))->fED = 0xFF;
    ((CObj *)(temp_r3))->fEE = 0xFF;
    ((CObj *)(temp_r3))->fEF = 0xFF;
    ((CObj *)(temp_r3))->fF0 = 0xFF;
    ((CObj *)(temp_r3))->fF1 = 0xFF;
    ((CObj *)(temp_r3))->fF2 = 0xFF;
    ((CObj *)(temp_r3))->fF3 = 0xFF;
    ((CObj *)(temp_r3))->fF4 = 0xFF;
    ((CObj *)(temp_r3))->fF5 = 0xFF;
    ((CObj *)(temp_r3))->fF6 = 0xFF;
    ((CObj *)(temp_r3))->fF7 = 0xFF;
    ((CObj *)(temp_r3))->fF8 = 0xFF;
    ((CObj *)(temp_r3))->fF9 = 0xFF;
    ((CObj *)(temp_r3))->fFA = 0xFF;
    ((CObj *)(temp_r3))->fFB = 0xFF;
    ((CObj *)(temp_r3))->fFC = 0xFF;
    ((CObj *)(temp_r3))->fFD = 0xFF;
    ((CObj *)(temp_r3))->fFE = 0xFF;
    ((CObj *)(temp_r3))->fFF = 0xFF;
    return;
block_54:
    fn_801ADC44((s32) arg0, (s32) arg1, (s32) &lbl_80219CA8);
block_55:
    return;
}
