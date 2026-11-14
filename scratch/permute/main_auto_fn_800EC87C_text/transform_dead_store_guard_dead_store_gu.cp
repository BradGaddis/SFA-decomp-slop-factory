#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D38E4(void *);
extern "C" M2C_UNK fn_800D3CE8(void *, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80215158;
__declspec(section ".data") extern M2C_UNK lbl_802151D8;
extern "C" f32 lbl_803855E8;
extern "C" f32 lbl_803861BC;
extern "C" f32 lbl_80389814;
extern "C" const f32 lbl_8038981C;
extern "C" const f32 lbl_80389840;
extern "C" f32 lbl_80389844;
extern "C" f32 lbl_80389848;
extern "C" const f32 lbl_8038984C;
extern "C" const f32 lbl_80389850;

extern "C" void *memcpy(...);
extern "C" u32 fn_800EC87C(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 spD0;
    f32 spCC;
    f32 spC8;
    M2C_UNK sp58;
    M2C_UNK sp54;
    f32 sp8;
    M2C_UNK sp4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 phi_f0_4;
    f32 temp_f5;
    f32 temp_f6;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u32 temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r4;
    void *temp_r5;
    u8 *temp_r6;
    f32 *phi_r7;
    f32 phi_f3;
    u8 *phi_r3;
    s32 phi_r4;
    f32 phi_f0;
    u8 *phi_r8;
    s32 phi_r9;
    s32 phi_ctr;
    f32 phi_f0_2;
    s32 phi_r3_2;
    u8 *phi_r4_2;
    f32 phi_f0_3;
    f32 temp_f4_2;
    s32 phi_ctr_2;
    u32 phi_r3_3;

    temp_f31 = lbl_803861BC;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (M2C_FIELD(arg0, f32 *, 0x14) + temp_f31);
    fn_800D3CE8(M2C_FIELD(arg0, void **, 4), (s32) arg1);
    if (fn_800D38E4(M2C_FIELD(arg0, void **, 4)) != 0U) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
        if (temp_r0 < 2) {
            if (temp_r0 < 0) {

            } else {
                M2C_FIELD(arg0, s32 *, 0x20) = 2;
            }
        }
    }
    M2C_STRUCT_COPY((s32) &sp54 + 4, (s32) (&lbl_80215158 - 4) + 4, 0x80);
    temp_f0 = lbl_80389844 * lbl_803855E8;
    spC8 = lbl_80389840 * lbl_803855E8;
    spCC = temp_f0;
    spD0 = temp_f0;
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x10) << 6;
    temp_r6 = (unsigned char *) (&temp_r3 + sp58);
    M2C_STRUCT_COPY((s32) &sp4 + 4, (s32) (&lbl_802151D8 - 4) + 4, 0x50);
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x20);
    phi_r7 = &sp8;
    phi_r3_3 = temp_r3;
    if (temp_r0_2 != 1) {
        if (temp_r0_2 < 1) {
            if (temp_r0_2 < 0) {
                return temp_r3;
            }
            phi_f0 = lbl_8038981C;
            phi_r8 = (unsigned char *) (arg0 + 0x24);
            phi_r9 = 0;
            phi_ctr = 4;
            do {
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x14);
                temp_f3 = *phi_r7;
                ((s32)0);
                if (temp_f2 != temp_f3) {
                    ((s32)0);
                    if (temp_f2 == lbl_80389848) {
                        phi_f3 = lbl_8038981C;
                    } else {
                        phi_f3 = (temp_f2 - temp_f3) / (lbl_80389848 - temp_f3);
                    }
                    phi_r3 = temp_r6;
                    phi_r4 = 0;
loop_18:
                    if (phi_f3 > M2C_FIELD(phi_r3, f32 *, 8)) {
                        phi_r3 += 4;
                        phi_r4 += 1;
                        goto loop_18;
                    }
                    temp_r0_3 = phi_r4 * 4;
                    temp_r4 = temp_r6 + temp_r0_3;
                    temp_f4 = M2C_FIELD(temp_r4, f32 *, 4);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0x14) * phi_f0;
                    temp_f5 = (phi_f3 - temp_f4) / (M2C_FIELD(temp_r4, f32 *, 8) - temp_f4);
                    M2C_FIELD(phi_r8, f32 *, 0) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xE8) * ((temp_f5 * ((M2C_FIELD(temp_r4, f32 *, 0x18) * phi_f0) - temp_f6)) + temp_f6));
                    temp_f2_2 = M2C_FIELD(temp_r4, f32 *, 0x24);
                    if (temp_f2_2 != lbl_80389814) {
                        M2C_FIELD(phi_r8, f32 *, 4) = (f32) (M2C_FIELD(phi_r8, f32 *, 0) * temp_f2_2);
                    }
                    temp_r5 = phi_r7 + temp_r0_3;
                    temp_r3_2 = M2C_FIELD(arg0, void **, 4);
                    temp_f4_2 = M2C_FIELD(temp_r4, f32 *, 0x30) * M2C_FIELD(temp_r5, f32 *, 4);
                    M2C_FIELD(phi_r8, f32 *, 8) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0xE8) * ((temp_f5 * ((M2C_FIELD(temp_r4, f32 *, 0x34) * M2C_FIELD(temp_r5, f32 *, 8)) - temp_f4_2)) + temp_f4_2));
                    phi_r3_3 = (u32) temp_r3_2;
                    if (((phi_r9 != 0) || ((u32) M2C_FIELD(arg0, u32 *, 0x1C) != 0U)) && (lbl_8038981C == M2C_FIELD(temp_r4, f32 *, 8))) {
                        M2C_FIELD(phi_r8, f32 *, 0xC) = (f32) (lbl_8038981C - temp_f5);
                    }
                }
                temp_ctr = phi_ctr - 1;
                phi_r7 += 0x14;
                phi_f0 += M2C_FIELD(temp_r6, f32 *, 0);
                phi_r8 += 0x10;
                phi_r9 += 1;
                phi_ctr = temp_ctr;
            } while (temp_ctr != 0);
            temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x14);
            if (temp_f2_3 < lbl_8038984C) {
                phi_f0_2 = lbl_80389814;
            } else {
                ((s32)0);
                if (temp_f2_3 == lbl_80389848) {
                    phi_f0_2 = lbl_8038981C;
                } else {
                    phi_f0_2 = (temp_f2_3 - lbl_8038984C) / lbl_8038984C;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x18) = phi_f0_2;
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x14) == lbl_80389848) {
                phi_r3_2 = 1;
                if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) != 0U) {
                    phi_r3_2 = 2;
                }
                M2C_FIELD(arg0, s32 *, 0x20) = phi_r3_2;
                return (u32) phi_r3_2;
            }
            /* Duplicate return node #45. Try simplifying control flow for better match */
            return phi_r3_3;
        }
        if (temp_r0_2 < 3) {
            temp_f3_2 = lbl_80389850 * temp_f31;
            phi_r4_2 = (unsigned char *) (arg0 + 0x24);
            phi_ctr_2 = 2;
            do {
                M2C_FIELD(phi_r4_2, f32 *, 0) = (f32) (M2C_FIELD(phi_r4_2, f32 *, 0) + temp_f3_2);
                M2C_FIELD(phi_r4_2, f32 *, 8) = (f32) -((temp_f31 * (M2C_FIELD(temp_r6, f32 *, 0x3C) * M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xE8))) - M2C_FIELD(phi_r4_2, f32 *, 8));
                temp_f0_2 = M2C_FIELD(phi_r4_2, f32 *, 0xC);
                if (temp_f0_2 > temp_f3_2) {
                    phi_f0_3 = temp_f0_2 - temp_f3_2;
                } else {
                    phi_f0_3 = lbl_80389814;
                }
                M2C_FIELD(phi_r4_2, f32 *, 0xC) = phi_f0_3;
                if (M2C_FIELD(phi_r4_2, f32 *, 0xC)) M2C_FIELD(phi_r4_2, f32 *, 0x10) = (f32) (M2C_FIELD(phi_r4_2, f32 *, 0x10) + temp_f3_2);
                temp_r3_3 = M2C_FIELD(arg0, void **, 4);
                M2C_FIELD(phi_r4_2, f32 *, 0x18) = (f32) -((temp_f31 * (M2C_FIELD(temp_r6, f32 *, 0x3C) * M2C_FIELD(temp_r3_3, f32 *, 0xE8))) - M2C_FIELD(phi_r4_2, f32 *, 0x18));
                temp_f0_3 = M2C_FIELD(phi_r4_2, f32 *, 0x1C);
                phi_r3_3 = (u32) temp_r3_3;
                if (temp_f0_3 > temp_f3_2) {
                    phi_f0_4 = temp_f0_3 - temp_f3_2;
                } else {
                    phi_f0_4 = lbl_80389814;
                }
                M2C_FIELD(phi_r4_2, f32 *, 0x1C) = phi_f0_4;
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r4_2 += 0x20;
                phi_ctr_2 = temp_ctr_2;
            } while (temp_ctr_2 != 0);
            if (lbl_80389814 == M2C_FIELD(arg0, f32 *, 0x30)) {
                M2C_FIELD(arg0, s32 *, 0x20) = 3;
            }
        }
        /* Duplicate return node #45. Try simplifying control flow for better match */
        return phi_r3_3;
    }
    return phi_r3_3;
}
