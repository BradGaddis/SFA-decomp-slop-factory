#include "types.h"






#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D38E4(void *);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_801F9500();

typedef struct {
    u8 pad_00[0x4];
    void * f04;
    u8 pad_08[0x8];
    f32 f14;
    f32 f10;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad_2C[0x4];
    f32 f30;
    u8 pad_34[0x4];
    f32 f38;
} CObj;

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D2D40;
extern "C" f32 lbl_803861BC;
extern "C" const f32 lbl_80389864;
extern "C" const f32 lbl_8038986C;
extern "C" const f32 lbl_80389878;
extern "C" f32 lbl_8038987C;
extern "C" f32 lbl_8038988C;
extern "C" const f32 lbl_803898B4;
extern "C" const f32 lbl_803898BC;
extern "C" const f32 lbl_803898CC;
extern "C" const f32 lbl_803898D0;
extern "C" f32 lbl_803898D4;
extern "C" f32 lbl_803898D8;
extern "C" f32 lbl_803898DC;
extern "C" const f32 lbl_803898E0;
extern "C" const f32 lbl_803898E4;
extern "C" const f32 lbl_803898E8;

extern "C" u32 fn_800EDA60(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 var_r4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f4;
    f32 var_f4_2;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r30;
    s32 var_r5;
    u8 var_r3;
    u32 temp_r4;

    if (fn_800D38E4((void *)((void *)((void *)(((CObj *)(arg0))->f04)))) != 0U) {
        ((CObj *)(arg0))->f10 = (f32) lbl_8038988C;
    }
    var_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 (*)(u32), 0xC)(arg0);
    if (var_r3 != 0) {
        temp_f31 = lbl_803861BC * ((CObj *)(arg0))->f14;
        ((CObj *)(arg0))->f18 = (f32) (((CObj *)(arg0))->f18 - temp_f31);
        if (((CObj *)(arg0))->f18 < lbl_80389864) {
            var_r30 = 0x3C;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 4U) {
                var_r30 = 0x1E;
            }
            ((CObj *)(arg0))->f18 = (f32) (lbl_803898CC + ((lbl_803898D0 * (f32) fn_801F9500()) / lbl_80389878));
            temp_f30 = (lbl_803898D4 * (f32) fn_801F9500()) / lbl_80389878;
            temp_f4 = ((lbl_803898D4 * (f32) fn_801F9500()) / lbl_80389878) + temp_f30;
            ((CObj *)(arg0))->f1C = (f32) ((((f32) var_r30 * (temp_f4 * (temp_f4 * temp_f4))) - ((CObj *)(arg0))->f28) / ((CObj *)(arg0))->f18);
        }
        ((CObj *)(arg0))->f28 = (f32) ((((CObj *)(arg0))->f1C * temp_f31) + ((CObj *)(arg0))->f28);
        if (((CObj *)(arg0))->f28 < lbl_80389864) {
            ((CObj *)(arg0))->f28 = (f32) lbl_80389864;
        }
        if (((CObj *)(arg0))->f28 > lbl_8038986C) {
            ((CObj *)(arg0))->f28 = (f32) lbl_8038986C;
        }
        ((CObj *)(arg0))->f20 = (f32) ((((CObj *)(arg0))->f24 * lbl_803861BC) + ((CObj *)(arg0))->f20);
        var_r4 = (u32) (&lbl_802D2D40);
        var_r5 = 0;
        ((CObj *)(arg0))->f38 = (f32) (lbl_803898D4 * (lbl_803898D8 * (lbl_803898BC + fn_8015F068( (M2C_UNK)((s32) (lbl_803898B4 * ((CObj *)(arg0))->f20)) ))));
        ((CObj *)(arg0))->f30 = (f32) lbl_803898DC;
        temp_f5 = ((CObj *)(arg0))->f30 * lbl_803861BC;
        var_ctr = 0x1E;
        do {
            M2C_FIELD(var_r4, f32 *, 4) = (f32) (M2C_FIELD(var_r4, f32 *, 4) - temp_f5);
            temp_f4_2 = M2C_FIELD(var_r4, f32 *, 4);
            if (temp_f4_2 < lbl_80389864) {
                M2C_FIELD(var_r4, f32 *, 4) = (f32) (temp_f4_2 + lbl_8038987C);
            }
            var_f4 = M2C_FIELD(var_r4, f32 *, 4);
            if (var_f4 < lbl_803898E0) {

            } else if (var_f4 > lbl_803898E4) {
                var_f4 = lbl_8038987C - var_f4;
            } else {
                var_f4 = lbl_803898E0;
            }
            if (var_f4 > lbl_80389864) {
                var_f0 = var_f4 / lbl_803898E0;
            } else {
                var_f0 = lbl_80389864;
            }
            *((u8 *) arg0+ (var_r5 + 0x40)) = (s8) (lbl_803898E8 * var_f0);
            M2C_FIELD(var_r4, f32 *, 0x10) = (f32) (M2C_FIELD(var_r4, f32 *, 0x10) - temp_f5);
            temp_f4_3 = M2C_FIELD(var_r4, f32 *, 0x10);
            temp_r4 = (u32) (var_r4 + 0xC);
            if (temp_f4_3 < lbl_80389864) {
                M2C_FIELD(temp_r4, f32 *, 4) = (f32) (temp_f4_3 + lbl_8038987C);
            }
            var_f4_2 = M2C_FIELD(temp_r4, f32 *, 4);
            if (var_f4_2 < lbl_803898E0) {

            } else if (var_f4_2 > lbl_803898E4) {
                var_f4_2 = lbl_8038987C - var_f4_2;
            } else {
                var_f4_2 = lbl_803898E0;
            }
            if (var_f4_2 > lbl_80389864) {
                var_f0_2 = var_f4_2 / lbl_803898E0;
            } else {
                var_f0_2 = lbl_80389864;
            }
            temp_r0 = var_r5 + 0x41;
            var_r4 = temp_r4 + 0xC;
            var_r5 += 2;
            var_r3 = (u8) (s32) (lbl_803898E8 * var_f0_2);
            *((u8 *) arg0+ temp_r0) = var_r3;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    return (u32) var_r3;
}
