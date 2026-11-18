#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u8 pad_1E[0x6];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
} CObj;

__declspec(section ".data") extern s16 lbl_8020ADC4;
__declspec(section ".data") extern M2C_UNK lbl_802B8690;
__declspec(section ".data") extern M2C_UNK lbl_802B869C;
extern "C" void *lbl_80385D9C;
extern "C" f32 lbl_80385DA0;
extern "C" const f32 lbl_80387DA4;
extern "C" const f32 lbl_80387DB0;
extern "C" const f32 lbl_80387DB4;
extern "C" const f32 lbl_80387DB8;

extern "C" u32 fn_8005F998(f32 farg0) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r6;
    s16 temp_r6_2;
    s16 temp_r9;
    s32 temp_ctr;
    f32 *phi_r6;
    f32 phi_f28;
    s16 *phi_r8;
    s32 phi_ctr;
    s32 phi_r11;
    f32 phi_f28_2;
    s32 phi_r10;

    temp_f2 = ((CObj *)(lbl_80385D9C))->f24;
    temp_f3 = ((CObj *)(lbl_80385D9C))->f28;
    temp_f4 = ((CObj *)(lbl_80385D9C))->f2C;
    temp_f5 = ((CObj *)(lbl_80385D9C))->f30;
    temp_f6 = ((CObj *)(lbl_80385D9C))->f34;
    temp_f7 = ((CObj *)(lbl_80385D9C))->f38;
    ((s32)0);
    if ((M2C_FIELD(&lbl_802B8690, f32 *, 0) == temp_f2) && (M2C_FIELD(&lbl_802B8690, f32 *, 0) < temp_f5)) {
        ((s32)0);
        if ((M2C_FIELD(&lbl_802B8690, f32 *, 4) == temp_f3) && (M2C_FIELD(&lbl_802B8690, f32 *, 4) < temp_f6)) {
            ((s32)0);
            if ((M2C_FIELD(&lbl_802B8690, f32 *, 8) == temp_f4) && (M2C_FIELD(&lbl_802B8690, f32 *, 8) < temp_f7)) {
                *((u8 *)0) = (s32) (((CObj *)(lbl_80385D9C))->f0C * (M2C_FIELD(&lbl_802B8690, f32 *, 0) - temp_f2));
                *((u8 *)0) = (s32) (((CObj *)(lbl_80385D9C))->f10 * (M2C_FIELD(&lbl_802B8690, f32 *, 4) - temp_f3));
                *((u8 *)0) = (s32) (((CObj *)(lbl_80385D9C))->f14 * (M2C_FIELD(&lbl_802B8690, f32 *, 8) - temp_f4));
                if ((s32) *((u8 *)0) < 0) {
                    *((u8 *)0) = 0;
                }
                temp_r6 = ((CObj *)(lbl_80385D9C))->f18;
                if ((s32) *((u8 *)0) >= temp_r6) {
                    *((u8 *)0) = temp_r6 - 1;
                }
                if ((s32) *((u8 *)0) < 0) {
                    *((u8 *)0) = 0;
                }
                temp_r5 = ((CObj *)(lbl_80385D9C))->f1A;
                if ((s32) *((u8 *)0) >= temp_r5) {
                    *((u8 *)0) = temp_r5 - 1;
                }
                if ((s32) *((u8 *)0) < 0) {
                    *((u8 *)0) = 0;
                }
                temp_r4 = ((CObj *)(lbl_80385D9C))->f1C;
                if ((s32) *((u8 *)0) >= temp_r4) {
                    *((u8 *)0) = temp_r4 - 1;
                }
                return 0U;
            }
        }
    }
    if (M2C_FIELD(&lbl_802B869C, f32 *, 0) > lbl_80387DB0) {
        temp_f13 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 0));
        *((s32 *) &spC) = lbl_80387DB4;
        sp8 = (temp_f2 - M2C_FIELD(&lbl_802B8690, f32 *, 0)) * temp_f13;
    } else if (M2C_FIELD(&lbl_802B869C, f32 *, 0) < lbl_80387DB8) {
        temp_f12 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 0));
        *((s32 *) &sp8) = lbl_80387DB4;
        spC = (temp_f5 - M2C_FIELD(&lbl_802B8690, f32 *, 0)) * temp_f12;
    } else {
        spC = lbl_80387DB4;
        sp8 = lbl_80387DB4;
    }
    if (M2C_FIELD(&lbl_802B869C, f32 *, 4) > lbl_80387DB0) {
        temp_f13_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 4));
        sp14 = lbl_80387DB4;
        sp10 = (temp_f3 - M2C_FIELD(&lbl_802B8690, f32 *, 4)) * temp_f13_2;
    } else if (M2C_FIELD(&lbl_802B869C, f32 *, 4) < lbl_80387DB8) {
        temp_f12_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 4));
        sp10 = lbl_80387DB4;
        sp14 = (temp_f6 - M2C_FIELD(&lbl_802B8690, f32 *, 4)) * temp_f12_2;
    } else {
        sp14 = lbl_80387DB4;
        sp10 = lbl_80387DB4;
    }
    if (M2C_FIELD(&lbl_802B869C, f32 *, 8) > lbl_80387DB0) {
        temp_f13_3 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 8));
        sp1C = lbl_80387DB4;
        sp18 = (temp_f4 - M2C_FIELD(&lbl_802B8690, f32 *, 8)) * temp_f13_3;
    } else if (M2C_FIELD(&lbl_802B869C, f32 *, 8) < lbl_80387DB8) {
        temp_f12_3 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 8));
        sp18 = lbl_80387DB4;
        sp1C = (temp_f7 - M2C_FIELD(&lbl_802B8690, f32 *, 8)) * temp_f12_3;
    } else {
        sp1C = lbl_80387DB4;
        sp18 = lbl_80387DB4;
    }
    phi_r6 = &sp8;
    phi_f28 = lbl_80385DA0;
    phi_r8 = &lbl_8020ADC4;
    phi_ctr = 6;
    phi_r11 = -1;
    phi_f28_2 = lbl_80385DA0;
    phi_r10 = 0;
    do {
        temp_f13_4 = *phi_r6;
        ((s32)0);
        if ((temp_f13_4 == lbl_80387DA4) && (temp_f13_4 < phi_f28) && ((temp_r9 = phi_r8[0], temp_f31 = (M2C_FIELD(&lbl_802B869C, f32 *, 0) * temp_f13_4) + M2C_FIELD(&lbl_802B8690, f32 *, 0), temp_f30 = (M2C_FIELD(&lbl_802B869C, f32 *, 4) * temp_f13_4) + M2C_FIELD(&lbl_802B8690, f32 *, 4), temp_f29 = (M2C_FIELD(&lbl_802B869C, f32 *, 8) * temp_f13_4) + M2C_FIELD(&lbl_802B8690, f32 *, 8), (((temp_r9 == 0)) != 0)) || ((((s32)0), ((temp_f31 == temp_f2) != 0)) && (temp_f31 < temp_f5))) && ((temp_r9 == 1) || ((((s32)0), ((temp_f30 == temp_f3) != 0)) && (temp_f30 < temp_f6))) && ((temp_r9 == 2) || ((((s32)0), ((temp_f29 == temp_f4) != 0)) && (temp_f29 < temp_f7)))) {
            phi_f28 = temp_f13_4;
            phi_r11 = phi_r10;
            phi_r11 = phi_r10;
            phi_f28_2 = temp_f13_4;
            phi_f28_2 = temp_f13_4;
        }
        temp_ctr = phi_ctr - 1;
        phi_r6 += 4;
        phi_r8 += 2;
        phi_ctr = temp_ctr;
        phi_r10 += 1;
    } while (temp_ctr);
    if (!(0 <= phi_r11)) {
            return 0U;
        }
            temp_f8 = (M2C_FIELD(&lbl_802B869C, f32 *, 4) * phi_f28_2) + M2C_FIELD(&lbl_802B8690, f32 *, 4);
            temp_f0 = (M2C_FIELD(&lbl_802B869C, f32 *, 0) * phi_f28_2) + M2C_FIELD(&lbl_802B8690, f32 *, 0);
            temp_f9 = (M2C_FIELD(&lbl_802B869C, f32 *, 8) * phi_f28_2) + M2C_FIELD(&lbl_802B8690, f32 *, 8);
            M2C_FIELD(&lbl_802B8690, f32 *, 4) = temp_f8;
            M2C_FIELD(&lbl_802B8690, f32 *, 0) = temp_f0;
            M2C_FIELD(&lbl_802B8690, f32 *, 8) = temp_f9;
            lbl_80385DA0 -= phi_f28_2;
            *((u8 *)0) = (s32) ((temp_f0 - temp_f2) / ((CObj *)(lbl_80385D9C))->f00);
            *((u8 *)0) = (s32) ((temp_f8 - temp_f3) / ((CObj *)(lbl_80385D9C))->f04);
            *((u8 *)0) = (s32) ((temp_f9 - temp_f4) / ((CObj *)(lbl_80385D9C))->f08);
            if ((s32) *((u8 *)0) < 0) {
            *((u8 *)0) = 0;
            }
            temp_r6_2 = ((CObj *)(lbl_80385D9C))->f18;
            if ((s32) *((u8 *)0) >= temp_r6_2) {
            *((u8 *)0) = temp_r6_2 - 1;
            }
            if ((s32) *((u8 *)0) < 0) {
            *((u8 *)0) = 0;
            }
            temp_r5_2 = ((CObj *)(lbl_80385D9C))->f1A;
            if ((s32) *((u8 *)0) >= temp_r5_2) {
            *((u8 *)0) = temp_r5_2 - 1;
            }
            if ((s32) *((u8 *)0) < 0) {
            *((u8 *)0) = 0;
            }
            temp_r4_2 = ((CObj *)(lbl_80385D9C))->f1C;
            if ((s32) *((u8 *)0) >= temp_r4_2) {
            *((u8 *)0) = temp_r4_2 - 1;
    }
    return -1U;
}
