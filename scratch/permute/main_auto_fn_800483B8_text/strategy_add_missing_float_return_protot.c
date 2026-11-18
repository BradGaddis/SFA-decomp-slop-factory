#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227558;
__declspec(section ".data") extern M2C_UNK lbl_80227618;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038775C;
extern const f32 lbl_80387770;
extern const f32 lbl_8038777C;

    extern M2C_UNK fn_80048954;
    extern M2C_UNK fn_800489A8;
    extern M2C_UNK fn_800490A0;
    extern M2C_UNK fn_800490CC;
u32 fn_800483B8(u32 arg0, u32 arg1) {
    s32 *temp_r3;
    s32 *temp_r3_2;
    s32 temp_ctr_2;
    s32 temp_ctr;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    u32 temp_r3_3;
    u32 temp_r3_4;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_3;
    void *temp_r7_4;
    s32 phi_r0;
    s32 phi_r0_2;
    u8 *phi_r4;
    u8 *phi_r3;
    u8 *phi_r5;
    s32 phi_ctr;
    u8 *phi_r4_2;
    u8 *phi_r3_2;
    u8 *phi_r5_2;
    s32 phi_ctr_2;
    s32 phi_r9;
    u8 *phi_r3_3;
    u8 *phi_r8;
    s32 phi_ctr_3;
    u8 *phi_r3_4;
    u8 *phi_r8_2;
    s32 phi_r9_2;
    s32 phi_ctr_4;

    M2C_FIELD(arg0, s8 *, 0) = (s8) arg1;
    if (!(!((s32) arg1 == 2))) {
        M2C_FIELD(arg0, s8 *, 0x155) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 0x155) = 0;
    }
    M2C_FIELD(arg0, s8 *, 0x156) = 1;
    M2C_FIELD(arg0, s8 *, 0x157) = 1;
    M2C_FIELD(arg0, s8 *, 0x158) = 1;
    M2C_FIELD(arg0, s8 *, 0x159) = 0;
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_8038777C;
    M2C_FIELD(arg0, s8 *, 0x15A) = 0;
    M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) lbl_8038777C;
    M2C_FIELD(arg0, s8 *, 0x15B) = 0;
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) lbl_80387770;
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, s32 **, 0x1A8) = NULL;
    temp_r3 = M2C_FIELD(arg0, s32 **, 0x1A8);
    if (temp_r3 == NULL) {
        phi_r0 = *temp_r3;
    } else {
        phi_r0 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x1AC) = phi_r0;
    M2C_FIELD(arg0, s32 **, 0x1DC) = NULL;
    temp_r3_2 = M2C_FIELD(arg0, s32 **, 0x1DC);
    if (temp_r3_2 != NULL) {
        phi_r0_2 = *temp_r3_2;
    } else {
        phi_r0_2 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x1E0) = phi_r0_2;
    M2C_FIELD(arg0, s8 *, 0x1F6) = 0;
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, s16 *, 0x1E8) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E6) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, s16 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1F2) = 0x100;
    M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) (fn_8003C8FC(0) * 0x600);
    M2C_FIELD(arg0, s8 *, 0x1F7) = 0;
    M2C_FIELD(arg0, s16 *, 0x1F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1FC) = 0;
    M2C_FIELD(arg0, f32 *, 0x200) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, s32 *, 0x168) = 0;
    M2C_FIELD(arg0, s32 *, 0x16C) = 0;
    M2C_FIELD(arg0, s32 *, 0x170) = 0;
    M2C_FIELD(arg0, s32 *, 0x174) = 0;
    M2C_FIELD(arg0, s32 *, 0x178) = 0;
    M2C_FIELD(arg0, s32 *, 0x17C) = 0;
    M2C_FIELD(arg0, s32 *, 0x180) = 0;
    M2C_FIELD(arg0, s32 *, 0x184) = 0;
    M2C_FIELD(arg0, s32 *, 0x188) = 0;
    M2C_FIELD(arg0, s32 *, 0x18C) = 0;
    M2C_FIELD(arg0, s32 *, 0x190) = 0;
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    temp_r3_3 = fn_8003D1D4((u32) &lbl_802B2900, (s32) arg0, -1, 0x3A0);
    phi_r3 = (void *) temp_r3_3;
    phi_r3_2 = (void *) temp_r3_3;
    if (temp_r3_3 != 0) {
        M2C_FIELD(temp_r3_3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800490CC);
        M2C_FIELD(temp_r3_3, void (**)(s32), 0x28) = (void (*)(int)) (fn_800490A0);
        if ((s32) arg1 == 2) {
            phi_r4 = (u8 *)(&lbl_80227618);
            phi_r5 = (void *) arg0;
            phi_ctr = 2;
            do {
                M2C_FIELD(phi_r3, f32 *, 0x80) = (f32) M2C_FIELD(phi_r4, f32 *, 4);
                M2C_FIELD(phi_r3, f32 *, 0x84) = (f32) M2C_FIELD(phi_r4, f32 *, 8);
                M2C_FIELD(phi_r3, f32 *, 0x88) = (f32) M2C_FIELD(phi_r4, f32 *, 0xC);
                M2C_FIELD(phi_r3, s32 *, 0x98) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x94) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x90) = 0;
                M2C_FIELD(phi_r3, f32 *, 0xA4) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, f32 *, 0xA0) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, f32 *, 0x9C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, s8 *, 0xAC) = 0;
                M2C_FIELD(phi_r3, s16 *, 0xB0) = 0;
                M2C_FIELD(phi_r5, s32 *, 0x168) = (s32) (phi_r3 + 0x40);
                M2C_FIELD(phi_r3, f32 *, 0x100) = (f32) M2C_FIELD(phi_r4, f32 *, 0x14);
                M2C_FIELD(phi_r3, f32 *, 0x104) = (f32) M2C_FIELD(phi_r4, f32 *, 0x18);
                M2C_FIELD(phi_r3, f32 *, 0x108) = (f32) M2C_FIELD(phi_r4, f32 *, 0x1C);
                M2C_FIELD(phi_r3, s32 *, 0x118) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x114) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x110) = 0;
                M2C_FIELD(phi_r3, f32 *, 0x124) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, f32 *, 0x120) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, f32 *, 0x11C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, s8 *, 0x12C) = 0;
                M2C_FIELD(phi_r3, s16 *, 0x130) = 0;
                M2C_FIELD(phi_r5, void **, 0x16C) = (void *) (phi_r3 + 0xC0);
                M2C_FIELD(phi_r3, f32 *, 0x180) = (f32) M2C_FIELD(phi_r4, f32 *, 0x24);
                M2C_FIELD(phi_r3, f32 *, 0x184) = (f32) M2C_FIELD(phi_r4, f32 *, 0x28);
                M2C_FIELD(phi_r3, f32 *, 0x188) = (f32) M2C_FIELD(phi_r4, f32 *, 0x2C);
                M2C_FIELD(phi_r3, s32 *, 0x198) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x194) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x190) = 0;
                M2C_FIELD(phi_r3, f32 *, 0x1A4) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, f32 *, 0x1A0) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, f32 *, 0x19C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3, s8 *, 0x1AC) = 0;
                M2C_FIELD(phi_r3, s16 *, 0x1B0) = 0;
                M2C_FIELD(phi_r5, void **, 0x170) = (void *) (phi_r3 + 0x140);
                temp_ctr = phi_ctr - 1;
                phi_r4 += 0x30;
                phi_r3 += 0x180;
                phi_r5 += 0xC;
                phi_ctr = temp_ctr;
            } while (temp_ctr != 0);
        } else {
            phi_r4_2 = (u8 *)(&lbl_80227558);
            phi_r5_2 = (void *) arg0;
            phi_ctr_2 = 2;
            do {
                M2C_FIELD(phi_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(phi_r4_2, f32 *, 4);
                M2C_FIELD(phi_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(phi_r4_2, f32 *, 8);
                M2C_FIELD(phi_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0xC);
                M2C_FIELD(phi_r3_2, s32 *, 0x98) = 0;
                M2C_FIELD(phi_r3_2, s32 *, 0x94) = 0;
                M2C_FIELD(phi_r3_2, s32 *, 0x90) = 0;
                M2C_FIELD(phi_r3_2, f32 *, 0xA4) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, f32 *, 0xA0) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, f32 *, 0x9C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, s8 *, 0xAC) = 0;
                M2C_FIELD(phi_r3_2, s16 *, 0xB0) = 0;
                M2C_FIELD(phi_r5_2, s32 *, 0x168) = (s32) (phi_r3_2 + 0x40);
                M2C_FIELD(phi_r3_2, f32 *, 0x100) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x14);
                M2C_FIELD(phi_r3_2, f32 *, 0x104) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x18);
                M2C_FIELD(phi_r3_2, f32 *, 0x108) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x1C);
                M2C_FIELD(phi_r3_2, s32 *, 0x118) = 0;
                M2C_FIELD(phi_r3_2, s32 *, 0x114) = 0;
                M2C_FIELD(phi_r3_2, s32 *, 0x110) = 0;
                M2C_FIELD(phi_r3_2, f32 *, 0x124) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, f32 *, 0x120) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, f32 *, 0x11C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, s8 *, 0x12C) = 0;
                M2C_FIELD(phi_r3_2, s16 *, 0x130) = 0;
                M2C_FIELD(phi_r5_2, void **, 0x16C) = (void *) (phi_r3_2 + 0xC0);
                M2C_FIELD(phi_r3_2, f32 *, 0x180) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x24);
                M2C_FIELD(phi_r3_2, f32 *, 0x184) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x28);
                M2C_FIELD(phi_r3_2, f32 *, 0x188) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x2C);
                M2C_FIELD(phi_r3_2, s32 *, 0x198) = 0;
                M2C_FIELD(phi_r3_2, s32 *, 0x194) = 0;
                M2C_FIELD(phi_r3_2, s32 *, 0x190) = 0;
                M2C_FIELD(phi_r3_2, f32 *, 0x1A4) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, f32 *, 0x1A0) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, f32 *, 0x19C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_2, s8 *, 0x1AC) = 0;
                M2C_FIELD(phi_r3_2, s16 *, 0x1B0) = 0;
                M2C_FIELD(phi_r5_2, void **, 0x170) = (void *) (phi_r3_2 + 0x140);
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r4_2 += 0x30;
                phi_r3_2 += 0x180;
                phi_r5_2 += 0xC;
                phi_ctr_2 = temp_ctr_2;
            } while (temp_ctr_2 != 0);
        }
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x380);
    phi_r3_3 = (void *) temp_r3_4;
    phi_r3_4 = (void *) temp_r3_4;
    if (temp_r3_4 != 0) {
        M2C_FIELD(temp_r3_4, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800489A8);
        M2C_FIELD(temp_r3_4, void (**)(s32), 0x28) = (void (*)(int)) (fn_80048954);
        if ((s32) arg1 == 2) {
            phi_r9 = 0;
            phi_r8 = (void *) arg0;
            phi_ctr_3 = 3;
            do {
                temp_r7 = (u8 *)&lbl_80227618 + ((phi_r9 + 6) * 0x10);
                M2C_FIELD(phi_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r7, f32 *, 4);
                M2C_FIELD(phi_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r7, f32 *, 8);
                temp_r7_2 = (u8 *)&lbl_80227618 + ((phi_r9 + 7) * 0x10);
                M2C_FIELD(phi_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r7, f32 *, 0xC);
                M2C_FIELD(phi_r3_3, s32 *, 0x98) = 0;
                M2C_FIELD(phi_r3_3, s32 *, 0x94) = 0;
                M2C_FIELD(phi_r3_3, s32 *, 0x90) = 0;
                M2C_FIELD(phi_r3_3, f32 *, 0xA4) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_3, f32 *, 0xA0) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_3, f32 *, 0x9C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_3, s8 *, 0xAC) = 0;
                M2C_FIELD(phi_r3_3, s16 *, 0xB0) = 0;
                M2C_FIELD(phi_r8, s32 *, 0x180) = (s32) (phi_r3_3 + 0x40);
                M2C_FIELD(phi_r3_3, f32 *, 0x100) = (f32) M2C_FIELD(temp_r7_2, f32 *, 4);
                M2C_FIELD(phi_r3_3, f32 *, 0x104) = (f32) M2C_FIELD(temp_r7_2, f32 *, 8);
                M2C_FIELD(phi_r3_3, f32 *, 0x108) = (f32) M2C_FIELD(temp_r7_2, f32 *, 0xC);
                M2C_FIELD(phi_r3_3, s32 *, 0x118) = 0;
                M2C_FIELD(phi_r3_3, s32 *, 0x114) = 0;
                M2C_FIELD(phi_r3_3, s32 *, 0x110) = 0;
                M2C_FIELD(phi_r3_3, f32 *, 0x124) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_3, f32 *, 0x120) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_3, f32 *, 0x11C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_3, s8 *, 0x12C) = 0;
                M2C_FIELD(phi_r3_3, s16 *, 0x130) = 0;
                M2C_FIELD(phi_r8, void **, 0x184) = (void *) (phi_r3_3 + 0xC0);
                temp_ctr_3 = phi_ctr_3 - 1;
                phi_r9 += 2;
                phi_r3_3 += 0x100;
                phi_r8 += 8;
                phi_ctr_3 = temp_ctr_3;
            } while (temp_ctr_3 != 0);
        } else {
            phi_r9_2 = 0;
            phi_r8_2 = (void *) arg0;
            phi_ctr_4 = 3;
            do {
                temp_r7_3 = (u8 *)&lbl_80227558 + ((phi_r9_2 + 6) * 0x10);
                M2C_FIELD(phi_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(temp_r7_3, f32 *, 4);
                M2C_FIELD(phi_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(temp_r7_3, f32 *, 8);
                temp_r7_4 = (u8 *)&lbl_80227558 + ((phi_r9_2 + 7) * 0x10);
                M2C_FIELD(phi_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(temp_r7_3, f32 *, 0xC);
                M2C_FIELD(phi_r3_4, s32 *, 0x98) = 0;
                M2C_FIELD(phi_r3_4, s32 *, 0x94) = 0;
                M2C_FIELD(phi_r3_4, s32 *, 0x90) = 0;
                M2C_FIELD(phi_r3_4, f32 *, 0xA4) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_4, f32 *, 0xA0) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_4, f32 *, 0x9C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_4, s8 *, 0xAC) = 0;
                M2C_FIELD(phi_r3_4, s16 *, 0xB0) = 0;
                M2C_FIELD(phi_r8_2, s32 *, 0x180) = (s32) (phi_r3_4 + 0x40);
                M2C_FIELD(phi_r3_4, f32 *, 0x100) = (f32) M2C_FIELD(temp_r7_4, f32 *, 4);
                M2C_FIELD(phi_r3_4, f32 *, 0x104) = (f32) M2C_FIELD(temp_r7_4, f32 *, 8);
                M2C_FIELD(phi_r3_4, f32 *, 0x108) = (f32) M2C_FIELD(temp_r7_4, f32 *, 0xC);
                M2C_FIELD(phi_r3_4, s32 *, 0x118) = 0;
                M2C_FIELD(phi_r3_4, s32 *, 0x114) = 0;
                M2C_FIELD(phi_r3_4, s32 *, 0x110) = 0;
                M2C_FIELD(phi_r3_4, f32 *, 0x124) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_4, f32 *, 0x120) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_4, f32 *, 0x11C) = (f32) lbl_80387770;
                M2C_FIELD(phi_r3_4, s8 *, 0x12C) = 0;
                M2C_FIELD(phi_r3_4, s16 *, 0x130) = 0;
                M2C_FIELD(phi_r8_2, void **, 0x184) = (void *) (phi_r3_4 + 0xC0);
                temp_ctr_4 = phi_ctr_4 - 1;
                phi_r9_2 += 2;
                phi_r3_4 += 0x100;
                phi_r8_2 += 8;
                phi_ctr_4 = temp_ctr_4;
            } while (temp_ctr_4 != 0);
        }
    }
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_80387770;
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_80387770;
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_80387770;
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    return 0U;
}
