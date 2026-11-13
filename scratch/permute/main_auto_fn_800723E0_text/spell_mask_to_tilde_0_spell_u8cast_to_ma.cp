#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80013160(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8001CDA4();

extern "C" M2C_UNK fn_8001475C(void *, M2C_UNK);                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
extern "C" void *lbl_80385190;
extern "C" void *lbl_803853A0;
extern "C" s32 lbl_80385B14;
extern "C" s16 lbl_80385E2C;
extern "C" const f32 lbl_8038805C;
extern "C" const f32 lbl_80388060;
extern "C" f32 lbl_80388078;

extern "C" u32 fn_800723E0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f5;
    s16 temp_r4;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r5_2;
    u32 phi_r3;

    fn_8001475C(&sp14, arg0 + 0x38);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x68);
    sp14 *= temp_f5;
    sp18 *= temp_f5;
    sp1C *= temp_f5;
    sp20 *= temp_f5;
    sp24 *= temp_f5;
    sp28 *= temp_f5;
    sp2C *= temp_f5;
    sp30 *= temp_f5;
    sp34 *= temp_f5;
    sp8 = M2C_FIELD(lbl_80385190, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x5C);
    spC = M2C_FIELD(lbl_80385190, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x60);
    sp10 = M2C_FIELD(lbl_80385190, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x64);
    fn_80013160(&sp8, &sp8, arg0 + 0x38);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x68);
    if (((sp10 * sp10) + ((sp8 * sp8) + (spC * spC))) < (temp_f0 * temp_f0)) {
        if (sp10 > lbl_8038805C) {
            temp_r5 = lbl_80385B14 * 2;
            *((u8 *)&lbl_802BD0A0 + temp_r5) = *((u8 *)&lbl_802BD0A0 + temp_r5) | M2C_FIELD(arg0, s16 *, 0x6C);
        } else {
            temp_r5_2 = lbl_80385B14 * 2;
            *((u8 *)&lbl_802BD0A0 + temp_r5_2) = *((u8 *)&lbl_802BD0A0 + temp_r5_2) & ~M2C_FIELD(arg0, s16 *, 0x6C);
        }
        if ((void *) lbl_803853A0 != NULL) {
            M2C_FIELD(lbl_803853A0, u8 *, 0x23D) = (M2C_FIELD & 0xFF)(arg0, s16 *, 0x6E);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x6C) == 0x800) {
                M2C_FIELD(lbl_803853A0, f32 *, 0x240) = (f32) M2C_FIELD(arg0, f32 *, 0x50);
                M2C_FIELD(lbl_803853A0, f32 *, 0x244) = (f32) M2C_FIELD(arg0, f32 *, 0x54);
                M2C_FIELD(lbl_803853A0, f32 *, 0x248) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
            } else {
                M2C_FIELD(lbl_803853A0, f32 *, 0x240) = (f32) -M2C_FIELD(arg0, f32 *, 0x50);
                M2C_FIELD(lbl_803853A0, f32 *, 0x244) = (f32) -M2C_FIELD(arg0, f32 *, 0x54);
                M2C_FIELD(lbl_803853A0, f32 *, 0x248) = (f32) -M2C_FIELD(arg0, f32 *, 0x58);
            }
        }
    }
    temp_r3 = fn_8001CDA4();
    phi_r3 = (u32) temp_r3;
    if (temp_r3 == 0) {
        temp_r4 = *((u8 *)&lbl_802BD0A0 + (lbl_80385B14 * 2));
        *((s32 *) &lbl_80385E2C) = temp_r4;
        phi_r3 = (u32) &lbl_802BD0A0;
        if (((void *) lbl_803853A0 != NULL) && ((s8) M2C_FIELD(lbl_803853A0, u8 *, 0x23D) != 0) && !(temp_r4 & ~0xFFFFF3FF)) {
            temp_f1 = (M2C_FIELD(lbl_803853A0, f32 *, 0x248) * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((M2C_FIELD(lbl_803853A0, f32 *, 0x240) * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (M2C_FIELD(lbl_803853A0, f32 *, 0x244) * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
            phi_r3 = (u32) lbl_80385190;
            if (temp_f1 > lbl_80388060) {
                lbl_80385E2C = temp_r4 | 0x400;
                return (u32) lbl_80385190;
            }
            if (temp_f1 < lbl_80388078) {
                lbl_80385E2C = temp_r4 | 0x800;
            }
            /* Duplicate return node #16. Try simplifying control flow for better match */
            return phi_r3;
        }
    }
    return phi_r3;
}
