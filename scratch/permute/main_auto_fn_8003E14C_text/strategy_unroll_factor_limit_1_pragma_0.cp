#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    u8 pad_00[0x6];
    u16 f06;
    u8 pad_08[0x38];
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad_4C[0x4];
    u32 f50;
    u32 f54;
    u32 f58;
    f32 f5C;
    f32 f60;
    u8 pad_64[0xC];
    u32 f70;
    u8 pad_74[0x4];
    u32 f78;
    u32 f7C;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8C;
    u32 f90;
    u32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    f32 fA8;
    f32 fAC;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
    f32 fC8;
    u8 pad_CC[0x8];
    f32 fD4;
    u16 fD8;
} CObj;

__declspec(section ".data") extern M2C_UNK lbl_80226928;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802B2B00;
extern "C" f32 lbl_80385B08;
extern "C" u8 lbl_80385D44[];
extern "C" s32 lbl_80385D48;
extern "C" const f32 lbl_80387540;
extern "C" const f32 lbl_80387544;
extern "C" const f32 lbl_80387548;
extern "C" const f32 lbl_8038754C;

extern "C" void fn_8003E14C(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 var_r26;
    s32 var_r8;
    u32 temp_r3_2;
    u32 var_r28;
    u8 *temp_r3;
    u8 *var_r27;
    u8 *var_r7;

    if (((s32) arg0 < 5) && ((s32) M2C_FIELD(arg1, s32 *, 0) > 0) && ((s32 *) M2C_FIELD(arg2, s32 **, 0) != NULL) && ((u32) M2C_FIELD(arg2, u32 *, 4) != 0U) && ((u32) M2C_FIELD(arg2, u32 *, 8) != 0U)) {
        temp_r3 = (unsigned char *) (*((u8 *)&lbl_802B2B00 + (arg0 * 4)));
        if (temp_r3 != NULL) {
            if (((s32) arg0 < 5) && (temp_r3 != NULL)) {
                M2C_FIELD(temp_r3, s8 *, 0x68) = 4;
            }
            var_r7 = temp_r3;
            M2C_FIELD(temp_r3, s32 *, 0x110) = 0;
            var_r8 = 0;
loop_11:
            if (var_r8 < (s32) M2C_FIELD(temp_r3, s32 *, 0x170)) {
                var_r8 += 1;
                temp_r5 = M2C_FIELD(var_r7, s32 *, 0x1D4);
                var_r7 += 4;
                M2C_FIELD(lbl_80385D44 + ((lbl_80385D48 * 4) + 0x38), M2C_UNK *, 0) = temp_r5;
                lbl_80385D48 += 1;
                goto loop_11;
            }
            M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r3, f32 *, 0x210);
            M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(temp_r3, f32 *, 0x214);
            M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(temp_r3, f32 *, 0x218);
            M2C_FIELD(temp_r3, s32 *, 0x130) = (s32) M2C_FIELD(temp_r3, s32 *, 0x220);
            M2C_FIELD(temp_r3, s32 *, 0x134) = (s32) M2C_FIELD(temp_r3, s32 *, 0x224);
            M2C_FIELD(temp_r3, s32 *, 0x138) = (s32) M2C_FIELD(temp_r3, s32 *, 0x228);
            M2C_FIELD(temp_r3, f32 *, 0x13C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x22C);
            M2C_FIELD(temp_r3, f32 *, 0x140) = (f32) M2C_FIELD(temp_r3, f32 *, 0x230);
            M2C_FIELD(temp_r3, s32 **, 0x150) = (s32 *) M2C_FIELD(arg2, s32 **, 0);
            M2C_FIELD(temp_r3, u32 *, 0x154) = (u32) M2C_FIELD(arg2, u32 *, 4);
            M2C_FIELD(temp_r3, u32 *, 0x158) = (u32) M2C_FIELD(arg2, u32 *, 8);
            ((s32)0);
            if (lbl_80385B08 == farg0) {
                var_f1 = lbl_80387540;
            } else {
                var_f1 = lbl_80385B08 / farg0;
            }
            M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_80387544;
            var_r28 = arg1;
            var_r27 = temp_r3;
            M2C_FIELD(temp_r3, f32 *, 0x160) = var_f1;
            var_r26 = 0;
            M2C_FIELD(temp_r3, s32 *, 0x164) = (s32) ((s32)0);
loop_22:
            temp_r0 = M2C_FIELD(arg1, s32 *, 0);
            if (var_r26 < temp_r0) {
                temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
                if (temp_r3_2 != 0) {
                    ((CObj *)(temp_r3_2))->f06 = (u16) (((CObj *)(temp_r3_2))->f06 | 0x8000);
                    ((CObj *)(temp_r3_2))->f48 = (f32) lbl_80387544;
                    ((CObj *)(temp_r3_2))->f44 = (f32) lbl_80387544;
                    ((CObj *)(temp_r3_2))->f40 = (f32) lbl_80387544;
                    ((CObj *)(temp_r3_2))->f58 = 0;
                    ((CObj *)(temp_r3_2))->f54 = 0;
                    ((CObj *)(temp_r3_2))->f50 = 0;
                    ((CObj *)(temp_r3_2))->f5C = (f32) lbl_80387548;
                    ((CObj *)(temp_r3_2))->f60 = (f32) lbl_80387540;
                    ((CObj *)(temp_r3_2))->f70 = 0;
                    ((CObj *)(temp_r3_2))->f78 = arg0;
                    ((CObj *)(temp_r3_2))->f7C = var_r26;
                    ((CObj *)(temp_r3_2))->f80 = (unsigned int) ((s32 *) M2C_FIELD(arg2, s32 **, 0));
                    ((CObj *)(temp_r3_2))->f84 = (u32) M2C_FIELD(arg2, u32 *, 4);
                    ((CObj *)(temp_r3_2))->f88 = (u32) M2C_FIELD(arg2, u32 *, 8);
                    ((CObj *)(temp_r3_2))->f8C = (s32) *M2C_FIELD(arg2, s32 **, 0);
                    ((CObj *)(temp_r3_2))->f90 = (s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 2);
                    ((CObj *)(temp_r3_2))->fC0 = (f32) lbl_80387544;
                    ((CObj *)(temp_r3_2))->fC4 = (f32) lbl_80387544;
                    ((CObj *)(temp_r3_2))->f94 = (s32) M2C_FIELD(&lbl_80226928, s32 *, 0);
                    ((CObj *)(temp_r3_2))->f98 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 4);
                    ((CObj *)(temp_r3_2))->f9C = (f32) M2C_FIELD(&lbl_80226928, f32 *, 8);
                    ((CObj *)(temp_r3_2))->fA0 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0xC);
                    ((CObj *)(temp_r3_2))->fA4 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x10);
                    if ((s32) ((CObj *)(temp_r3_2))->f90 == 1) {
                        ((CObj *)(temp_r3_2))->fA8 = (f32) lbl_80387540;
                        ((CObj *)(temp_r3_2))->fAC = (f32) lbl_80387540;
                        ((CObj *)(temp_r3_2))->fB0 = (f32) lbl_80387544;
                        ((CObj *)(temp_r3_2))->fB4 = (f32) lbl_80387540;
                        ((CObj *)(temp_r3_2))->fB8 = (f32) lbl_80387544;
                        ((CObj *)(temp_r3_2))->fBC = (f32) lbl_80387544;
                    } else {
                        ((CObj *)(temp_r3_2))->fA8 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x14);
                        ((CObj *)(temp_r3_2))->fAC = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x18);
                        ((CObj *)(temp_r3_2))->fB0 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x1C);
                        ((CObj *)(temp_r3_2))->fB4 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x20);
                        ((CObj *)(temp_r3_2))->fB8 = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x24);
                        ((CObj *)(temp_r3_2))->fBC = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x28);
                    }
                    ((CObj *)(temp_r3_2))->fC8 = (f32) lbl_8038754C;
                    ((CObj *)(temp_r3_2))->fD4 = (f32) lbl_80387540;
                    ((CObj *)(temp_r3_2))->fD8 = -1;
                    M2C_FIELD(var_r28, M2C_UNK (**)(u32, f32), 8)(temp_r3_2, lbl_8038754C);
                }
                M2C_FIELD(var_r27, u32 *, 0x1D4) = temp_r3_2;
                var_r28 += 4;
                var_r27 += 4;
                var_r26 += 1;
                goto loop_22;
            }
            M2C_FIELD(temp_r3, s32 *, 0x170) = temp_r0;
            M2C_FIELD(temp_r3, f32 *, 0x1B4) = (f32) lbl_80387540;
            M2C_FIELD(temp_r3, f32 *, 0x1B8) = (f32) lbl_80387544;
            temp_r3_3 = M2C_FIELD(arg1, s32 *, 4);
            M2C_FIELD(temp_r3, s32 *, 0x1C4) = temp_r3_3;
            M2C_FIELD(temp_r3, s32 *, 0x1B0) = temp_r3_3;
            M2C_FIELD(M2C_FIELD((temp_r3 + (M2C_FIELD(temp_r3, s32 *, 0x1B0) * 4)), void **, 0x1D4), s32 *, 0x74) = 1;
            M2C_FIELD(temp_r3, s32 *, 0x1F4) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1C0) = 0;
        }
    }
}
