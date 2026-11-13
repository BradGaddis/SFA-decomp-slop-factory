#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801DA1CC(M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    u16 f00;
    u8 pad_02[0x2];
    u16 f04;
    u8 pad_06[0x2];
    u16 f08;
    u8 pad_0A[0x2];
    u16 f0C;
    u8 pad_0E[0x2];
    u16 f10;
    u8 pad_12[0x2];
    u16 f14;
    u8 pad_16[0x2];
    u16 f18;
    u8 pad_1A[0x2];
    u16 f1C;
    u8 pad_1E[0x2];
    u16 f20;
    u8 pad_22[0x2];
    u16 f24;
    u8 pad_26[0x2];
    u16 f28;
    u8 pad_2A[0x2];
    u16 f2C;
    u8 pad_2E[0x2];
    u16 f30;
    u8 pad_32[0x2];
    u16 f34;
    u8 pad_36[0x2];
    u16 f38;
    u8 pad_3A[0x2];
    u16 f3C;
    u8 pad_3E[0x2];
    u16 f40;
    u8 pad_42[0x2];
    u16 f44;
    u8 pad_46[0x2];
    u16 f48;
    u8 pad_4A[0x2];
    u16 f4C;
    u8 pad_4E[0x2];
    u16 f50;
    u8 pad_52[0x2];
    u16 f54;
    u8 pad_56[0x2];
    u16 f58;
    u8 pad_5A[0x2];
    u16 f5C;
    u8 pad_5E[0x2];
    u16 f60;
    u8 pad_62[0x2];
    u16 f64;
    u8 pad_66[0x2];
    u16 f68;
    u8 pad_6A[0x2];
    u16 f6C;
    u8 pad_6E[0x2];
    u16 f70;
    u8 pad_72[0x2];
    u16 f74;
    u8 pad_76[0x2];
    u16 f78;
    u8 pad_7A[0x2];
    u16 f7C;
} CObj;

extern "C" void fn_801D30B0(u32 arg0, u32 arg1, u32 arg2) {
    s32 spC;
    s32 sp8;
    s16 temp_r7_10;
    s16 temp_r7_11;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r10;
    s32 temp_r3_3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_4;
    s32 temp_r8_10;
    s32 var_ctr;
    s32 var_ctr_4;
    s32 var_r12;
    s32 var_r6_2;
    s32 var_r7_2;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_5;
    u32 temp_r12;
    u32 temp_r12_2;
    u32 temp_r12_3;
    u32 temp_r12_4;
    u32 temp_r12_5;
    u32 temp_r12_6;
    u32 temp_r12_7;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r6_3;
    u32 temp_r6_5;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    u32 temp_r7_7;
    u32 temp_r7_8;
    u32 temp_r7_9;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 temp_r8_4;
    u32 temp_r8_5;
    u32 temp_r8_6;
    u32 temp_r8_7;
    u32 temp_r8_8;
    u32 temp_r8_9;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r6;
    void *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;
    void *temp_r3_2;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r9;
    u8 *var_r7;

    temp_r30 = M2C_FIELD(arg0, void **, 0x1FB8);
    temp_r3 = (unsigned char *) (arg0 + 0x11D8);
    M2C_FIELD(arg0, s32 *, 0xD44) = (s32) M2C_FIELD(arg1, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0xD48) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0xD4C) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0xD50) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0xD54) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, s32 *, 0xD58) = (s32) M2C_FIELD(arg1, s32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0xD5C) = (s32) M2C_FIELD(arg1, s32 *, 0x14);
    M2C_FIELD(arg0, s16 *, 0xD60) = (s16) (s8) M2C_FIELD(arg1, u8 *, 0x54);
    M2C_FIELD(arg0, s16 *, 0xD62) = 0;
    if ((s32) arg2 != 0) {
        if (0 < 0x40) {
            var_r7 = temp_r3;
            var_ctr = 2;
            do {
                ((CObj *)(var_r7))->f00 = -1;
                ((CObj *)(var_r7))->f04 = -1;
                ((CObj *)(var_r7))->f08 = -1;
                ((CObj *)(var_r7))->f0C = -1;
                ((CObj *)(var_r7))->f10 = -1;
                ((CObj *)(var_r7))->f14 = -1;
                ((CObj *)(var_r7))->f18 = -1;
                ((CObj *)(var_r7))->f1C = -1;
                ((CObj *)(var_r7))->f20 = -1;
                ((CObj *)(var_r7))->f24 = -1;
                ((CObj *)(var_r7))->f28 = -1;
                ((CObj *)(var_r7))->f2C = -1;
                ((CObj *)(var_r7))->f30 = -1;
                ((CObj *)(var_r7))->f34 = -1;
                ((CObj *)(var_r7))->f38 = -1;
                ((CObj *)(var_r7))->f3C = -1;
                ((CObj *)(var_r7))->f40 = -1;
                ((CObj *)(var_r7))->f44 = -1;
                ((CObj *)(var_r7))->f48 = -1;
                ((CObj *)(var_r7))->f4C = -1;
                ((CObj *)(var_r7))->f50 = -1;
                ((CObj *)(var_r7))->f54 = -1;
                ((CObj *)(var_r7))->f58 = -1;
                ((CObj *)(var_r7))->f5C = -1;
                ((CObj *)(var_r7))->f60 = -1;
                ((CObj *)(var_r7))->f64 = -1;
                ((CObj *)(var_r7))->f68 = -1;
                ((CObj *)(var_r7))->f6C = -1;
                ((CObj *)(var_r7))->f70 = -1;
                ((CObj *)(var_r7))->f74 = -1;
                ((CObj *)(var_r7))->f78 = -1;
                ((CObj *)(var_r7))->f7C = -1;
                var_r7 += 0x80;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        M2C_FIELD(temp_r3, s16 *, 2) = -1;
    } else {
        temp_r0 = M2C_FIELD(arg1, s32 *, 0x18);
        if ((temp_r0 == 1) || (temp_r0 == 2)) {
            var_r7_2 = M2C_FIELD(arg1, s32 *, 0x14);
            temp_r6 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x164), s32 *, 0x6C);
            if (temp_r6 > var_r7_2) {
                var_r7_2 += 0x400;
            }
            var_r12 = temp_r6 + 1;
            var_r6 = var_r7_2 - var_r12;
            if (var_r12 < var_r7_2) {
                temp_r0_2 = var_r6 >> 3U;
                var_ctr_2 = temp_r0_2;
                if (temp_r0_2 != 0) {
                    do {
                        temp_r8 = (u32) var_r12 >> 0x1FU;
                        temp_r7 = (var_r12 << 0x1A) - temp_r8;
                        temp_r12 = var_r12 + 1;
                        temp_r8_2 = temp_r12 >> 0x1FU;
                        temp_r12_2 = temp_r12 + 1;
                        temp_r7_2 = (temp_r12 << 0x1A) - temp_r8_2;
                        temp_r8_3 = temp_r12_2 >> 0x1FU;
                        temp_r7_3 = (temp_r12_2 << 0x1A) - temp_r8_3;
                        temp_r12_3 = temp_r12_2 + 1;
                        *(temp_r3 + ((((temp_r7 << 6) | (temp_r7 >> 0x1AU)) + temp_r8) * 4)) = -1;
                        temp_r8_4 = temp_r12_3 >> 0x1FU;
                        temp_r7_4 = (temp_r12_3 << 0x1A) - temp_r8_4;
                        temp_r12_4 = temp_r12_3 + 1;
                        *(temp_r3 + ((((temp_r7_2 << 6) | (temp_r7_2 >> 0x1AU)) + temp_r8_2) * 4)) = -1;
                        temp_r8_5 = temp_r12_4 >> 0x1FU;
                        temp_r7_5 = (temp_r12_4 << 0x1A) - temp_r8_5;
                        temp_r12_5 = temp_r12_4 + 1;
                        *(temp_r3 + ((((temp_r7_3 << 6) | (temp_r7_3 >> 0x1AU)) + temp_r8_3) * 4)) = -1;
                        temp_r8_6 = temp_r12_5 >> 0x1FU;
                        temp_r7_6 = (temp_r12_5 << 0x1A) - temp_r8_6;
                        temp_r12_6 = temp_r12_5 + 1;
                        *(temp_r3 + ((((temp_r7_4 << 6) | (temp_r7_4 >> 0x1AU)) + temp_r8_4) * 4)) = -1;
                        temp_r8_7 = temp_r12_6 >> 0x1FU;
                        temp_r7_7 = (temp_r12_6 << 0x1A) - temp_r8_7;
                        *(temp_r3 + ((((temp_r7_5 << 6) | (temp_r7_5 >> 0x1AU)) + temp_r8_5) * 4)) = -1;
                        temp_r12_7 = temp_r12_6 + 1;
                        *(temp_r3 + ((((temp_r7_6 << 6) | (temp_r7_6 >> 0x1AU)) + temp_r8_6) * 4)) = -1;
                        temp_r8_8 = temp_r12_7 >> 0x1FU;
                        var_r12 = temp_r12_7 + 1;
                        temp_r7_8 = (temp_r12_7 << 0x1A) - temp_r8_8;
                        *(temp_r3 + ((((temp_r7_7 << 6) | (temp_r7_7 >> 0x1AU)) + temp_r8_7) * 4)) = -1;
                        *(temp_r3 + ((((temp_r7_8 << 6) | (temp_r7_8 >> 0x1AU)) + temp_r8_8) * 4)) = -1;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                    var_r6 &= 7;
                    if (var_r6 != 0) {
                        goto block_13;
                    }
                } else {
block_13:
                    var_ctr_3 = var_r6;
                    do {
                        temp_r8_9 = (u32) var_r12 >> 0x1FU;
                        temp_r7_9 = (var_r12 << 0x1A) - temp_r8_9;
                        var_r12 += 1;
                        *(temp_r3 + ((((temp_r7_9 << 6) | (temp_r7_9 >> 0x1AU)) + temp_r8_9) * 4)) = -1;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            }
        }
    }
    temp_r6_2 = M2C_FIELD(arg1, s32 *, 0x14);
    temp_r6_3 = (u32) temp_r6_2 >> 0x1FU;
    temp_r5 = (temp_r6_2 << 0x1A) - temp_r6_3;
    temp_r10 = ((temp_r5 << 6) | (temp_r5 >> 0x1AU)) + temp_r6_3;
    temp_r8_10 = temp_r10 * 4;
    temp_r9 = temp_r3 + temp_r8_10;
    M2C_FIELD(temp_r9, s16 *, 0) = (s16) M2C_FIELD(arg0, s16 *, 0xD60);
    if ((s32) arg2 != 0) {
        M2C_FIELD(temp_r9, s16 *, 2) = 0;
    } else if (((s32) M2C_FIELD(arg1, s32 *, 0x14) == 0) && ((s16) M2C_FIELD(temp_r3, s16 *, 2) == -1)) {
        M2C_FIELD(temp_r3, s16 *, 2) = 0;
    } else {
        var_r6_2 = 0;
        var_ctr_4 = 0x40;
loop_21:
        temp_r5_2 = (temp_r10 - var_r6_2) + 0x3F;
        temp_r5_3 = temp_r5_2 >> 0x1FU;
        temp_r0_3 = (temp_r5_2 << 0x1A) - temp_r5_3;
        temp_r0_4 = (((temp_r0_3 << 6) | (temp_r0_3 >> 0x1AU)) + temp_r5_3) * 4;
        temp_r7_10 = *(temp_r3 + temp_r0_4);
        if (temp_r7_10 != -1) {
            M2C_FIELD((temp_r3 + temp_r8_10), s16 *, 2) = (s16) (temp_r7_10 + M2C_FIELD((temp_r3 + temp_r0_4), s16 *, 2));
        } else {
            var_r6_2 += 1;
            var_ctr_4 -= 1;
            if (var_ctr_4 != 0) {
                goto loop_21;
            }
        }
    }
    temp_r5_4 = temp_r3 + temp_r8_10;
    M2C_FIELD(arg0, s16 *, 0xD62) = (s16) M2C_FIELD(temp_r5_4, s16 *, 2);
    if ((s32) M2C_FIELD(arg1, s32 *, 0x18) == 3) {
        temp_r7_11 = M2C_FIELD(temp_r9, s16 *, 0);
        if (temp_r7_11 != 0) {
            temp_r6_4 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x164), s32 *, 0x6C);
            temp_r6_5 = (u32) temp_r6_4 >> 0x1FU;
            temp_r0_5 = (temp_r6_4 << 0x1A) - temp_r6_5;
            temp_r3_2 = temp_r3 + ((((temp_r0_5 << 6) | (temp_r0_5 >> 0x1AU)) + temp_r6_5) * 4);
            M2C_FIELD(temp_r3_2, s16 *, 2) = (s16) (temp_r7_11 + M2C_FIELD(temp_r5_4, s16 *, 2));
            M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x164), s16 *, 0x2E) = (s16) M2C_FIELD(temp_r3_2, s16 *, 2);
            temp_r31 = (unsigned char *) (M2C_FIELD(temp_r30, void **, 0x164));
            fn_801DA1CC((s32) (temp_r31 + 0x10), (s32) &sp8, (s32) &spC);
            M2C_FIELD(temp_r31, s32 *, 0x30) = (s32) (sp8 - M2C_FIELD(arg0, s32 *, 0xD88));
            M2C_FIELD(temp_r31, s32 *, 0x34) = spC;
            M2C_FIELD(temp_r31, s32 *, 0xC) = 1;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xDB4) <= (s32) M2C_FIELD(temp_r31, s32 *, 0x30)) {
                M2C_FIELD(arg0, s32 *, 0xD90) = (s32) M2C_FIELD(temp_r31, s32 *, 0xC);
                M2C_FIELD(arg0, s32 *, 0xD94) = (s32) M2C_FIELD(temp_r31, s32 *, 0x10);
                M2C_FIELD(arg0, s32 *, 0xD98) = (s32) M2C_FIELD(temp_r31, s32 *, 0x14);
                M2C_FIELD(arg0, s32 *, 0xD9C) = (s32) M2C_FIELD(temp_r31, s32 *, 0x18);
                M2C_FIELD(arg0, s32 *, 0xDA0) = (s32) M2C_FIELD(temp_r31, s32 *, 0x1C);
                M2C_FIELD(arg0, s32 *, 0xDA4) = (s32) M2C_FIELD(temp_r31, s32 *, 0x20);
                M2C_FIELD(arg0, s32 *, 0xDA8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x24);
                M2C_FIELD(arg0, s32 *, 0xDAC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x28);
                M2C_FIELD(arg0, s32 *, 0xDB0) = (s32) M2C_FIELD(temp_r31, s32 *, 0x2C);
                M2C_FIELD(arg0, s32 *, 0xDB4) = (s32) M2C_FIELD(temp_r31, s32 *, 0x30);
                M2C_FIELD(arg0, s32 *, 0xDB8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x34);
            }
            temp_r5_5 = M2C_FIELD(temp_r30, void **, 0x164);
            M2C_FIELD(temp_r5_5, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x34);
            M2C_FIELD(temp_r5_5, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0xE8C) + (M2C_FIELD(temp_r5_5, s32 *, 0x30) - M2C_FIELD(arg0, s32 *, 0xE64)));
            M2C_FIELD(temp_r5_5, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x30);
            M2C_FIELD(temp_r5_5, s32 *, 0x50) = (s32) (M2C_FIELD(temp_r5_5, s32 *, 0x30) + M2C_FIELD(arg0, s32 *, 0xE8C));
            temp_r3_3 = M2C_FIELD(temp_r5_5, s32 *, 0x38);
            if ((s32) M2C_FIELD(arg0, s32 *, 0xFAC) < temp_r3_3) {
                M2C_FIELD(arg0, s32 *, 0xFAC) = temp_r3_3;
                M2C_FIELD(arg0, s32 *, 0xFB0) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x3C);
            }
        }
    }
}
