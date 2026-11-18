#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_1DC2C(); /* extern */
extern M2C_UNK fn_8001475C();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_data_CE8;
__declspec(section ".data") extern M2C_UNK lbl_12_data_CF8;
__declspec(section ".data") extern f32 lbl_12_rodata_C18;
__declspec(section ".data") extern f32 lbl_12_rodata_C1C;
__declspec(section ".data") extern f32 lbl_12_rodata_C20;
__declspec(section ".data") extern f32 lbl_12_rodata_C3C;
__declspec(section ".data") extern f32 lbl_12_rodata_C40;
__declspec(section ".data") extern f32 lbl_12_rodata_C44;
__declspec(section ".data") extern f32 lbl_12_rodata_C48;
__declspec(section ".data") extern f32 lbl_12_rodata_C4C;
__declspec(section ".data") extern f32 lbl_12_rodata_C50;
extern M2C_UNK lbl_8021D1E0;
extern M2C_UNK lbl_802CD9C0;
extern u8 *lbl_80385190;

extern f32 fn_80013454();
extern f32 fn_8015F068();
void fn_12_1E094(u8 *arg0) {
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    M2C_UNK sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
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
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f27_3;
    f32 temp_f27_4;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f28_4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r29;
    M2C_UNK *phi_r26;
    M2C_UNK *phi_r27;
    s32 phi_r29;
    u8 *phi_r24;
    M2C_UNK *phi_r26_2;
    s32 phi_r27_2;
    M2C_UNK *phi_r29_2;
    s32 phi_r25;
    M2C_UNK *phi_r30;
    M2C_UNK *phi_r26_3;
    s32 phi_r27_3;
    u8 *phi_r29_3;
    M2C_UNK *phi_r28;
    s32 phi_r26_4;
    M2C_UNK *phi_r27_4;
    s32 phi_r25_2;
    u8 *phi_r23;
    s32 phi_r24_2;

    sp48 = lbl_12_rodata_C18;
    *((s32 *) &sp4C) = lbl_12_rodata_C1C;
    sp50 = lbl_12_rodata_C18;
    fn_800131C4(&sp48, &sp48, arg0 + 0xC0);
    temp_f24 = (lbl_12_rodata_C44 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x128) << 5)) + lbl_12_rodata_C40;
    temp_f27 = M2C_FIELD(arg0, f32 *, 0xE4) + M2C_FIELD(arg0, f32 *, 0xCC);
    temp_f26 = M2C_FIELD(arg0, f32 *, 0xE8) + M2C_FIELD(arg0, f32 *, 0xD0);
    temp_f31 = lbl_12_rodata_C48;
    temp_f25 = M2C_FIELD(arg0, f32 *, 0xEC) + M2C_FIELD(arg0, f32 *, 0xD4);
    temp_f29 = lbl_12_rodata_C4C;
    temp_f28 = lbl_12_rodata_C3C;
    temp_f23 = lbl_12_rodata_C20;
    phi_r26 = &lbl_12_data_CE8;
    phi_r27 = &lbl_802CD9C0;
    phi_r29 = 0;
    phi_r30 = &lbl_12_data_CE8;
loop_1:
    sp44 = temp_f29;
    sp3C = temp_f31 * (f32) M2C_FIELD(phi_r26, s16 *, 0);
    sp40 = temp_f31 * (f32) M2C_FIELD(phi_r26, s16 *, 2);
    fn_800131C4(&sp3C, &sp3C, lbl_80385190 + 0x2C);
    temp_f3 = sp3C + temp_f27;
    temp_f2 = sp40 + temp_f26;
    temp_f1 = sp44 + temp_f25;
    sp3C = temp_f3;
    *((s32 *) &sp40) = temp_f2;
    sp44 = temp_f1;
    sp3C = temp_f3 - M2C_FIELD(lbl_80385190, f32 *, 0);
    sp40 = temp_f2 - M2C_FIELD(lbl_80385190, f32 *, 4);
    sp44 = temp_f1 - M2C_FIELD(lbl_80385190, f32 *, 8);
    fn_800131C4(&sp3C, &sp3C, lbl_80385190 + 0x5C);
    temp_f2_2 = sp3C * temp_f28;
    temp_f1_2 = sp40 * temp_f28;
    temp_f0 = sp44 * temp_f28;
    *((s32 *) &sp3C) = temp_f2_2;
    sp40 = temp_f1_2;
    sp44 = temp_f0;
    fn_80013454(temp_f1_2, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_r29 = phi_r29 + 1;
    M2C_FIELD(phi_r27, f32 *, 0) = sp3C;
    M2C_FIELD(phi_r27, f32 *, 4) = sp40;
    M2C_FIELD(phi_r27, f32 *, 8) = temp_f0;
    M2C_FIELD(phi_r27, f32 *, 0x10) = temp_f23;
    M2C_FIELD(phi_r27, f32 *, 0x14) = temp_f23;
    M2C_FIELD(phi_r27, f32 *, 0x18) = temp_f23;
    M2C_FIELD(phi_r27, f32 *, 0x1C) = temp_f24;
    M2C_FIELD(phi_r27, f32 *, 0x20) = (f32) ((M2C_FIELD(phi_r26, s16 *, 0) * 0xC) + 0x10);
    M2C_FIELD(phi_r27, f32 *, 0x24) = (f32) ((M2C_FIELD(phi_r26, s16 *, 2) * 0xC) + 0x10);
    phi_r26 += 4;
    phi_r27 += 0x30;
    phi_r29 = temp_r29;
    if (temp_r29 < 4) {
        goto loop_1;
    }
    fn_8015D214((s32) &lbl_8021D1E0);
    fn_801723C0((s32) &lbl_802CD9C0, 4, 0x10003793, 0x02000114);
    *((s32 *) &temp_f31_2) = lbl_12_rodata_C18;
    phi_r24 = arg0 + 0x130;
    phi_r25 = 0;
loop_3:
    if (!(M2C_FIELD(phi_r24, f32 *, 0x44) > temp_f31_2)) {
        goto block_7;
    }
    fn_8001475C(&sp54, phi_r24);
    temp_f30 = lbl_12_rodata_C48;
    sp78 += lbl_12_rodata_C44 * M2C_FIELD(arg0, f32 *, 0xCC);
    temp_f28_2 = lbl_12_rodata_C18;
    temp_f23_2 = lbl_12_rodata_C20;
    sp7C += lbl_12_rodata_C44 * M2C_FIELD(arg0, f32 *, 0xD0);
    sp80 += lbl_12_rodata_C44 * M2C_FIELD(arg0, f32 *, 0xD4);
    sp10 = M2C_FIELD(phi_r24, f32 *, 0x30);
    temp_f27_2 = M2C_FIELD(phi_r24, f32 *, 0x40);
    sp14 = M2C_FIELD(phi_r24, f32 *, 0x34);
    phi_r26_2 = &lbl_12_data_CF8;
    phi_r27_2 = 0;
    phi_r29_2 = &lbl_802CD9C0;
loop_5:
    temp_f1_3 = temp_f30 * (f32) M2C_FIELD(phi_r26_2, s16 *, 2);
    temp_f2_3 = temp_f30 * (f32) M2C_FIELD(phi_r26_2, s16 *, 0);
    sp38 = temp_f1_3;
    sp30 = temp_f2_3;
    temp_f0_2 = -((temp_f27_2 * (f32) (phi_r27_2 >> 2)) - temp_f1_3);
    sp34 = temp_f28_2;
    sp38 = temp_f0_2;
    fn_80013454(temp_f1_3, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_r27 = phi_r27_2 + 1;
    M2C_FIELD(phi_r29_2, f32 *, 0) = sp30;
    M2C_FIELD(phi_r29_2, f32 *, 4) = sp34;
    M2C_FIELD(phi_r29_2, f32 *, 8) = temp_f0_2;
    M2C_FIELD(phi_r29_2, f32 *, 0x10) = temp_f23_2;
    M2C_FIELD(phi_r29_2, f32 *, 0x14) = temp_f23_2;
    M2C_FIELD(phi_r29_2, f32 *, 0x18) = temp_f23_2;
    M2C_FIELD(phi_r29_2, f32 *, 0x1C) = (f32) *(&sp10 + (phi_r27_2 & 0xFFFFFFFC));
    M2C_FIELD(phi_r29_2, f32 *, 0x20) = (f32) ((M2C_FIELD(phi_r26_2, s16 *, 0) * 0xC) + 0x10);
    M2C_FIELD(phi_r29_2, f32 *, 0x24) = (f32) ((M2C_FIELD(phi_r26_2, s16 *, 2) * 0xC) + 0x10);
    phi_r26_2 += 4;
    phi_r27_2 = temp_r27;
    phi_r29_2 += 0x30;
    if (temp_r27 < 8) {
        goto loop_5;
    }
    fn_8015D214((s32) &lbl_8021D1E0);
    fn_801723C0((s32) &lbl_802CD9C0, 8, 0x10003793, 0x02000114);
block_7:
    temp_r25 = phi_r25 + 1;
    phi_r24 += 0x4C;
    phi_r25 = temp_r25;
    if ((temp_r25 < 9) != 0) {
        goto loop_3;
    }
    temp_f25_2 = (sp48 + M2C_FIELD(arg0, f32 *, 0xE4)) - M2C_FIELD(arg0, f32 *, 0xCC);
    temp_f26_2 = (sp4C + M2C_FIELD(arg0, f32 *, 0xE8)) - M2C_FIELD(arg0, f32 *, 0xD0);
    temp_f24_2 = (sp50 + M2C_FIELD(arg0, f32 *, 0xEC)) - M2C_FIELD(arg0, f32 *, 0xD4);
    temp_f27_3 = (lbl_12_rodata_C44 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x128) << 5)) + lbl_12_rodata_C40;
    temp_f31_3 = lbl_12_rodata_C48;
    temp_f29_2 = lbl_12_rodata_C4C;
    temp_f28_3 = lbl_12_rodata_C3C;
    temp_f23_3 = lbl_12_rodata_C20;
    phi_r26_3 = &lbl_802CD9C0;
    phi_r27_3 = 0;
loop_9:
    sp2C = temp_f29_2;
    sp24 = temp_f31_3 * (f32) M2C_FIELD(phi_r30, s16 *, 0);
    sp28 = temp_f31_3 * (f32) M2C_FIELD(phi_r30, s16 *, 2);
    fn_800131C4(&sp24, &sp24, lbl_80385190 + 0x2C);
    temp_f3_2 = sp24 + temp_f25_2;
    temp_f2_4 = sp28 + temp_f26_2;
    temp_f1_4 = sp2C + temp_f24_2;
    sp24 = temp_f3_2;
    sp28 = temp_f2_4;
    sp2C = temp_f1_4;
    sp24 = temp_f3_2 - M2C_FIELD(lbl_80385190, f32 *, 0);
    sp28 = temp_f2_4 - M2C_FIELD(lbl_80385190, f32 *, 4);
    sp2C = temp_f1_4 - M2C_FIELD(lbl_80385190, f32 *, 8);
    fn_800131C4(&sp24, &sp24, lbl_80385190 + 0x5C);
    temp_f2_5 = sp24 * temp_f28_3;
    temp_f1_5 = sp28 * temp_f28_3;
    temp_f0_3 = sp2C * temp_f28_3;
    sp24 = temp_f2_5;
    sp28 = temp_f1_5;
    sp2C = temp_f0_3;
    fn_80013454(temp_f1_5, temp_f2_5, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_r27_2 = phi_r27_3 + 1;
    M2C_FIELD(phi_r26_3, f32 *, 0) = sp24;
    M2C_FIELD(phi_r26_3, f32 *, 4) = sp28;
    M2C_FIELD(phi_r26_3, f32 *, 8) = temp_f0_3;
    M2C_FIELD(phi_r26_3, f32 *, 0x10) = temp_f23_3;
    M2C_FIELD(phi_r26_3, f32 *, 0x14) = temp_f23_3;
    M2C_FIELD(phi_r26_3, f32 *, 0x18) = temp_f23_3;
    M2C_FIELD(phi_r26_3, f32 *, 0x1C) = temp_f27_3;
    M2C_FIELD(phi_r26_3, f32 *, 0x20) = (f32) ((M2C_FIELD(phi_r30, s16 *, 0) * 0xC) + 0x10);
    M2C_FIELD(phi_r26_3, f32 *, 0x24) = (f32) ((M2C_FIELD(phi_r30, s16 *, 2) * 0xC) + 0x10);
    phi_r30 += 4;
    phi_r26_3 += 0x30;
    phi_r27_3 = temp_r27_2;
    if (temp_r27_2 < 4) {
        goto loop_9;
    }
    fn_8015D214((s32) &lbl_8021D1E0);
    fn_801723C0((s32) &lbl_802CD9C0, 4, 0x10003793, 0x02000114);
    temp_f28_4 = lbl_12_rodata_C18;
    phi_r29_3 = arg0 + 0x130;
    phi_r25_2 = 0;
loop_11:
    if (!(M2C_FIELD(phi_r29_3, f32 *, 0x44) > temp_f28_4)) {
        goto block_15;
    }
    fn_8001475C(&sp54, phi_r29_3);
    temp_f29_3 = lbl_12_rodata_C48;
    sp78 += -((lbl_12_rodata_C44 * M2C_FIELD(arg0, f32 *, 0xCC)) - sp48);
    temp_f31_4 = lbl_12_rodata_C18;
    temp_f24_3 = lbl_12_rodata_C20;
    sp7C += -((lbl_12_rodata_C44 * M2C_FIELD(arg0, f32 *, 0xD0)) - sp4C);
    sp80 += -((lbl_12_rodata_C44 * M2C_FIELD(arg0, f32 *, 0xD4)) - sp50);
    sp8 = M2C_FIELD(phi_r29_3, f32 *, 0x30);
    temp_f27_4 = M2C_FIELD(phi_r29_3, f32 *, 0x40);
    spC = M2C_FIELD(phi_r29_3, f32 *, 0x34);
    phi_r28 = &lbl_12_data_CF8;
    phi_r26_4 = 0;
    phi_r27_4 = &lbl_802CD9C0;
loop_13:
    temp_f1_6 = temp_f29_3 * (f32) M2C_FIELD(phi_r28, s16 *, 2);
    temp_f2_6 = temp_f29_3 * (f32) M2C_FIELD(phi_r28, s16 *, 0);
    sp20 = temp_f1_6;
    sp18 = temp_f2_6;
    temp_f0_4 = -((temp_f27_4 * (f32) (phi_r26_4 >> 2)) - temp_f1_6);
    sp1C = temp_f31_4;
    sp20 = temp_f0_4;
    fn_80013454(temp_f1_6, temp_f2_6, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_r26 = phi_r26_4 + 1;
    M2C_FIELD(phi_r27_4, f32 *, 0) = sp18;
    M2C_FIELD(phi_r27_4, f32 *, 4) = sp1C;
    M2C_FIELD(phi_r27_4, f32 *, 8) = temp_f0_4;
    M2C_FIELD(phi_r27_4, f32 *, 0x10) = temp_f24_3;
    M2C_FIELD(phi_r27_4, f32 *, 0x14) = temp_f24_3;
    M2C_FIELD(phi_r27_4, f32 *, 0x18) = temp_f24_3;
    M2C_FIELD(phi_r27_4, f32 *, 0x1C) = (f32) *(&sp8 + (phi_r26_4 & 0xFFFFFFFC));
    M2C_FIELD(phi_r27_4, f32 *, 0x20) = (f32) ((M2C_FIELD(phi_r28, s16 *, 0) * 0xC) + 0x10);
    M2C_FIELD(phi_r27_4, f32 *, 0x24) = (f32) ((M2C_FIELD(phi_r28, s16 *, 2) * 0xC) + 0x10);
    phi_r28 += 4;
    phi_r26_4 = temp_r26;
    phi_r27_4 += 0x30;
    if (temp_r26 < 8) {
        goto loop_13;
    }
    fn_8015D214((s32) &lbl_8021D1E0);
    fn_801723C0((s32) &lbl_802CD9C0, 8, 0x10003793, 0x02000114);
block_15:
    temp_r25_2 = phi_r25_2 + 1;
    phi_r29_3 += 0x4C;
    phi_r25_2 = temp_r25_2;
    if (temp_r25_2 < 9) {
        goto loop_11;
    }
    temp_f25_3 = lbl_12_rodata_C18;
    temp_f24_4 = lbl_12_rodata_C50;
    phi_r23 = arg0 + 0x130;
    phi_r24_2 = 0;
loop_17:
    if (!(M2C_FIELD(phi_r23, f32 *, 0x44) > temp_f25_3)) {
        goto block_20;
    }
    temp_f2_7 = M2C_FIELD(phi_r23, f32 *, 0x38);
    if (!(temp_f2_7 > temp_f24_4)) {
        goto block_20;
    }
    fn_12_1DC2C(phi_r23, M2C_FIELD(arg0, s32 *, 0x128), phi_r24_2, M2C_FIELD(phi_r23, f32 *, 0x40), M2C_FIELD(phi_r23, f32 *, 0x30) * temp_f2_7, M2C_FIELD(phi_r23, f32 *, 0x34) * M2C_FIELD(phi_r23, f32 *, 0x3C));
block_20:
    temp_r24 = phi_r24_2 + 1;
    phi_r23 += 0x4C;
    phi_r24_2 = temp_r24;
    if (temp_r24 < 9) {
        goto loop_17;
    }
    return;
}
