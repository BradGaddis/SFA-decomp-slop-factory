#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800134B4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" void *lbl_803861D8;

extern "C" void *memcpy(...);
extern "C" u32 fn_800DFB3C(u32 arg0) {
    s32 sp64;
    u32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp8;
    f32 temp_f6;
    f32 temp_f5;
    f32 temp_f7;
    s32 temp_r31;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r29;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    u32 phi_r0;
    u32 phi_r0_2;
    s32 phi_r5;
    s32 phi_r4;
    u32 phi_r0_3;
    void **phi_r4_2;
    void *phi_r4_3;
    void **phi_r4_4;
    void *phi_r5_2;
    u32 phi_r3;

    u8 *sp20;
    u8 *sp1C;
    u8 *sp18;
    u8 *sp14;
    u8 *sp10;
    u8 *spC;
    u8 *sp2C;
    u8 *sp28;
    u8 *sp24;
    u8 *sp34;
    u8 *sp30;
    temp_r31 = arg0 + 8;
    temp_r3_3 = M2C_FIELD(arg0, void **, 8);
    temp_r0 = M2C_FIELD(temp_r3_3, u8 *, 4);
    phi_r3 = (u32) temp_r3_3;
    if (temp_r0 != 0) {
        phi_r0 = M2C_FIELD(temp_r31 + temp_r0, M2C_UNK *, 0);
    } else {
        phi_r0 = 0U;
    }
    if (phi_r0 != 0U) {
        if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 0x800) {
            temp_r0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 9);
            if (temp_r0_2 != 0) {
                phi_r0_2 = temp_r31 + temp_r0_2;
            } else {
                phi_r0_2 = 0U;
            }
            if (phi_r0_2 != 0U) {
                temp_r0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 9);
                if (temp_r0_3 != 0) {
                    phi_r4 = temp_r31 + temp_r0_3;
                } else {
                    phi_r4 = 0;
                }
                temp_r3_2 = M2C_FIELD(arg0, void **, 8);
                temp_r0_4 = M2C_FIELD(temp_r3_2, u8 *, 7);
                if (temp_r0_4 != 0) {
                    phi_r5 = temp_r31 + temp_r0_4;
                } else {
                    phi_r5 = 0;
                }
                M2C_STRUCT_COPY(phi_r5, phi_r4, 0x30);
                return (u32) temp_r3_2;
            }
            temp_r4 = M2C_FIELD(arg0, void **, 8);
            temp_r3 = (void *) (temp_r31 + M2C_FIELD(temp_r4, u8 *, 0xA));
            temp_r4_2 = (void *) (temp_r31 + M2C_FIELD(temp_r4, u8 *, 8));
            M2C_FIELD(temp_r4_2, f32 *, 0) = (f32) M2C_FIELD(temp_r3, f32 *, 0);
            M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) M2C_FIELD(temp_r3, f32 *, 4);
            M2C_FIELD(temp_r4_2, f32 *, 8) = (f32) M2C_FIELD(temp_r3, f32 *, 8);
            return (u32) temp_r3;
        }
        temp_r0_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 9);
        if (temp_r0_5 != 0) {
            phi_r0_3 = temp_r31 + temp_r0_5;
        } else {
            phi_r0_3 = 0U;
        }
        if (phi_r0_3 != 0U) {
            temp_r0_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
            if (temp_r0_6 != 0) {
                phi_r4_2 = (void **) (M2C_FIELD(temp_r31 + temp_r0_6, M2C_UNK *, 0));
            } else {
                phi_r4_2 = (void **) 0;
            }
            if ((u8) M2C_FIELD(*phi_r4_2, u8 *, 7) != 0) {

            }
            if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 9) != 0) {

            }
            fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r29 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 7);
            sp38 = sp8;
            sp3C = (int) (spC);
            sp40 = (int) (sp10);
            sp44 = (int) (sp14);
            sp48 = (int) (sp18);
            sp4C = (int) (sp1C);
            sp50 = (int) (sp20);
            sp54 = (int) (sp24);
            sp58 = (int) (sp28);
            sp5C = (int) (sp2C);
            sp60 = (unsigned int) (sp30);
            sp64 = (int) (sp34);
            if (temp_r29 != 0) {
                phi_r4_3 = (void *) (temp_r31 + temp_r29);
            } else {
                phi_r4_3 = (void *) 0;
            }
            M2C_FIELD(phi_r4_3, s32 *, 0) = sp38;
            M2C_FIELD(phi_r4_3, s32 *, 4) = sp3C;
            if (M2C_FIELD(phi_r4_3, s32 *, 4)) M2C_FIELD(phi_r4_3, s32 *, 8) = sp40;
            M2C_FIELD(phi_r4_3, s32 *, 0xC) = sp44;
            M2C_FIELD(phi_r4_3, s32 *, 0x10) = sp48;
            M2C_FIELD(phi_r4_3, s32 *, 0x14) = sp4C;
            M2C_FIELD(phi_r4_3, s32 *, 0x18) = sp50;
            M2C_FIELD(phi_r4_3, s32 *, 0x1C) = sp54;
            M2C_FIELD(phi_r4_3, s32 *, 0x20) = sp58;
            M2C_FIELD(phi_r4_3, s32 *, 0x24) = sp5C;
            M2C_FIELD(phi_r4_3, u32 *, 0x28) = sp60;
            M2C_FIELD(phi_r4_3, s32 *, 0x2C) = sp64;
            return sp60;
        }
        temp_r0_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
        if (temp_r0_7 != 0) {
            phi_r4_4 = (void **) (M2C_FIELD(temp_r0_7 + temp_r31, M2C_UNK *, 0));
        } else {
            phi_r4_4 = (void **) 0;
        }
        temp_r0_8 = M2C_FIELD(*phi_r4_4, u8 *, 7);
        if (temp_r0_8 != 0) {
            phi_r5_2 = phi_r4_4 + temp_r0_8;
        } else {
            phi_r5_2 = (void *) 0;
        }
        temp_r4_3 = M2C_FIELD(arg0, void **, 8);
        temp_r3_4 = (void *) (temp_r31 + M2C_FIELD(temp_r4_3, u8 *, 0xA));
        temp_f5 = M2C_FIELD(temp_r3_4, f32 *, 4);
        temp_r4_4 = (void *) (temp_r31 + M2C_FIELD(temp_r4_3, u8 *, 8));
        temp_f6 = M2C_FIELD(temp_r3_4, f32 *, 0);
        temp_f7 = M2C_FIELD(temp_r3_4, f32 *, 8);
        M2C_FIELD(temp_r4_4, f32 *, 0) = (f32) (M2C_FIELD(phi_r5_2, f32 *, 0x24) + ((temp_f7 * M2C_FIELD(phi_r5_2, f32 *, 0x18)) + ((temp_f6 * M2C_FIELD(phi_r5_2, f32 *, 0)) + (temp_f5 * M2C_FIELD(phi_r5_2, f32 *, 0xC)))));
        M2C_FIELD(temp_r4_4, f32 *, 4) = (f32) (M2C_FIELD(phi_r5_2, f32 *, 0x28) + ((temp_f7 * M2C_FIELD(phi_r5_2, f32 *, 0x1C)) + ((temp_f6 * M2C_FIELD(phi_r5_2, f32 *, 4)) + (temp_f5 * M2C_FIELD(phi_r5_2, f32 *, 0x10)))));
        M2C_FIELD(temp_r4_4, f32 *, 8) = (f32) (M2C_FIELD(phi_r5_2, f32 *, 0x2C) + ((temp_f7 * M2C_FIELD(phi_r5_2, f32 *, 0x20)) + ((temp_f6 * M2C_FIELD(phi_r5_2, f32 *, 8)) + (temp_f5 * M2C_FIELD(phi_r5_2, f32 *, 0x14)))));
        phi_r3 = (u32) temp_r3_4;
        /* Duplicate return node #41. Try simplifying control flow for better match */
        return phi_r3;
    }
    return phi_r3;
}
