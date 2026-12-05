#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;

    extern void fn_800264B8(void);
extern void fn_800D335C(void *, void *, u32, u32, void *, u32, u32, u32, f32);
extern void fn_80025264(void *, f32);
extern void fn_8009145C(u32, void *, u32, u32, f32, f32);
extern void fn_800CDEF4(u32, u32, u32, void *, void *, u32, f32);
extern u8 *fn_8001F194(u32);
extern u32 fn_80024560(void *, void *);
extern u32 fn_80025774(void *, void *);
extern void fn_80025960(void *, void *);
extern void fn_80020318(void *);
extern void fn_8015D1C4(void);
extern void fn_8015D484(u32);
extern void fn_8015D2A4(u32);
extern void fn_8015D25C(void *);
extern void fn_8003CFD0(void *, void *);
extern void *fn_8003D1D4(void *, s32, s32, s32);

void fn_80027E64(u8 *arg0, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp44[0x2C];
    u8 sp18[0x2C];
    u32 outA[2];
    u32 outB[2];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f5;
    s16 temp_r27_2;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r3;
    u32 *var_r26;
    u32 temp_r28;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u32 var_r3;
    u8 temp_r27;
    u8 temp_r30;
    u8 temp_r31_2;
    u8 *temp_r26;
    u8 *temp_r26_2;
    u8 *temp_r28_2;

    var_f3 = farg2;
    var_f4 = farg3;
    var_f5 = farg4;
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 == 2) {
        goto block_9;
    }
    if (temp_r3 >= 2) {
        goto block_5;
    }
    if (temp_r3 == 0) {
        goto block_7;
    }
    if (temp_r3 >= 0) {
        goto block_8;
    }
    goto block_11;
block_5:
    if (temp_r3 >= 4) {
        goto block_11;
    }
    goto block_10;
block_7:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
    goto block_52;
block_8:
    var_f3 = M2C_FIELD(arg0, f32 *, 0x1A0);
    var_f4 = M2C_FIELD(arg0, f32 *, 0x1A4);
    var_f5 = M2C_FIELD(arg0, f32 *, 0x1A8);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
    goto block_11;
block_9:
    var_f3 = M2C_FIELD(arg0, f32 *, 0x80);
    var_f4 = M2C_FIELD(arg0, f32 *, 0x84);
    var_f5 = M2C_FIELD(arg0, f32 *, 0x88);
    goto block_11;
block_10:
    fn_8003CFD0((void *) &lbl_802B2900, arg0);
    return;
block_11:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x1BC);
    if (!(temp_f2 < M2C_FIELD(arg0, f32 *, 0x1C0))) {
        goto block_31;
    }
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) ((M2C_FIELD(arg0, f32 *, 0x1C4) * lbl_80385B08) + temp_f2);
    if (!(M2C_FIELD(arg0, f32 *, 0x1BC) >= M2C_FIELD(arg0, f32 *, 0x1C0))) {
        goto block_14;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    goto block_15;
block_14:
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xE0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xE4));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0xE8));
block_15:
    M2C_FIELD(arg0, f32 *, 0xF0) = var_f3;
    M2C_FIELD(arg0, f32 *, 0xF4) = var_f4;
    M2C_FIELD(arg0, f32 *, 0xF8) = var_f5;
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x165) != 0) {
        var_r3 = fn_80024560(arg0 + 0xEC, arg0 + 0x118);
    } else {
        var_r3 = fn_80025774(arg0 + 0xEC, arg0 + 0x118);
    }
    if ((s32) var_r3 == 0) {
        goto block_31;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), s16 *, 6) <= 0) {
        goto block_29;
    }
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x15C);
    temp_r30 = M2C_FIELD(arg0, u8 *, 0x116);
    temp_r27 = M2C_FIELD(arg0, u8 *, 0x138);
    temp_r28 = M2C_FIELD(arg0, u32 *, 0x118);
    if (temp_r31 < 0) {
        goto block_30;
    }
    if (temp_r31 >= 0xA8) {
        goto block_30;
    }
    if (temp_r31 == 0x17) {
        goto block_24;
    }
    if (temp_r31 != 0x20) {
        goto block_27;
    }
block_24:
    temp_r3_2 = fn_8003D1D4((void *) &lbl_802B2900, (s32) M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x400);
    if (temp_r3_2 == 0) {
        goto block_26;
    }
    temp_r3_3 = fn_8001F194((u32) (u16) temp_r31);
    M2C_FIELD(temp_r3_2, u32 *, 0x20) = (u32) fn_800264B8;
    M2C_FIELD(temp_r3_2, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0xC0) = temp_r31;
    M2C_FIELD(temp_r3_2, s16 *, 0xD4) = (s16) temp_r30;
    M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) lbl_803870D8;
    M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_2, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
    fn_800D335C(outA, temp_r3_2 + 0xD8, 0U, 0x2A2U, arg0 + 0x120, 0U, 0U, 1U, lbl_803870C8);
block_26:
    fn_8009145C(0x85U, arg0 + 0x120, 0U, 0U, lbl_803870C8, lbl_803870B8);
    goto block_30;
block_27:
    temp_r26 = (u8 *) &lbl_802A3050 + (temp_r31 * 0x28);
    temp_r26 += 6;
    if (*(s16 *) temp_r26 < 0) {
        goto block_30;
    }
    fn_8009145C(0x82U, arg0 + 0x120, 0U, 0U, lbl_803870C8, lbl_803870B8);
    fn_800CDEF4(0U, (u32) temp_r31, (u32) temp_r27, arg0 + 0x120, 0U, 1U, lbl_803870C8);
    memset(sp44, 0, 0x2C);
    *(u32 *) (sp44 + 0x24) = 0xF70;
    *(u32 *) (sp44) = temp_r28;
    *(u8 *) (sp44 + 0x20) = 1;
    *(f32 *) (sp44 + 0x4) = M2C_FIELD(arg0, f32 *, 0x120);
    *(f32 *) (sp44 + 0x8) = M2C_FIELD(arg0, f32 *, 0x124);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x128);
    *(f32 *) (sp44 + 0xC) = temp_f1;
    *(f32 *) (sp44 + 0x10) = (f32) *(s16 *) temp_r26;
    *(s16 *) (sp44 + 0x28) = (s16) temp_r31;
    *(u8 *) (sp44 + 0x2A) = temp_r30;
    fn_80025264(sp44, temp_f1);
    goto block_30;
block_29:
    fn_800CDEF4(M2C_FIELD(arg0, u32 *, 0x118), (u32) M2C_FIELD(arg0, s32 *, 0x15C), (u32) M2C_FIELD(arg0, u8 *, 0x138), arg0 + 0x120, arg0 + 0x12C, 1U, lbl_803870C8);
block_30:
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    goto block_52;
block_31:
    if (!(M2C_FIELD(arg0, f32 *, 0x1BC) >= M2C_FIELD(arg0, f32 *, 0x1C0))) {
        goto block_52;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1CC) == 0) {
        goto block_51;
    }
    var_r26 = M2C_FIELD(arg0, u32 **, 0x168);
    if (var_r26 == NULL) {
        goto block_36;
    }
    if ((u32) *var_r26 != (u32) M2C_FIELD(arg0, u32 *, 0x16C)) {
        goto block_36;
    }
    goto block_37;
block_36:
    var_r26 = NULL;
block_37:
    if (var_r26 == NULL) {
        goto block_40;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x170) != (u32) var_r26) {
        goto block_40;
    }
    fn_80025960(arg0 + 0xEC, arg0 + 0x170);
block_40:
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), s16 *, 6) <= 0) {
        goto block_50;
    }
    temp_r30_2 = M2C_FIELD(arg0, s32 *, 0x15C);
    temp_r31_2 = M2C_FIELD(arg0, u8 *, 0x116);
    temp_r27_2 = M2C_FIELD(arg0, s16 *, 0x160);
    if (temp_r30_2 < 0) {
        goto block_51;
    }
    if (temp_r30_2 >= 0xA8) {
        goto block_51;
    }
    if (temp_r30_2 == 0x17) {
        goto block_45;
    }
    if (temp_r30_2 != 0x20) {
        goto block_48;
    }
block_45:
    temp_r3_4 = fn_8003D1D4((void *) &lbl_802B2900, (s32) M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x400);
    if (temp_r3_4 == 0) {
        goto block_47;
    }
    temp_r3_5 = fn_8001F194((u32) (u16) temp_r30_2);
    M2C_FIELD(temp_r3_4, u32 *, 0x20) = (u32) fn_800264B8;
    M2C_FIELD(temp_r3_4, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0xC0) = temp_r30_2;
    M2C_FIELD(temp_r3_4, s16 *, 0xD4) = (s16) temp_r31_2;
    M2C_FIELD(temp_r3_4, f32 *, 0xC4) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_4, f32 *, 0xC8) = (f32) lbl_803870D8;
    M2C_FIELD(temp_r3_4, f32 *, 0xCC) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_4, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_5, s16 *, 6);
    M2C_FIELD(temp_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x140);
    M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x144);
    M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x148);
    M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) | 1);
    fn_800D335C(outB, temp_r3_4 + 0xD8, 0U, 0x2A2U, arg0 + 0x140, 0U, 0U, 1U, lbl_803870C8);
block_47:
    fn_8009145C(0x85U, arg0 + 0x140, 0U, 0U, lbl_803870C8, lbl_803870B8);
    goto block_51;
block_48:
    temp_r28_2 = (u8 *) &lbl_802A3050 + (temp_r30_2 * 0x28);
    temp_r28_2 += 6;
    if (*(s16 *) temp_r28_2 < 0) {
        goto block_51;
    }
    fn_8009145C(0x82U, arg0 + 0x140, 0U, 0U, lbl_803870C8, lbl_803870B8);
    fn_800CDEF4(0U, (u32) temp_r30_2, (u32) (u16) temp_r27_2, arg0 + 0x140, 0U, 1U, lbl_803870C8);
    memset(sp18, 0, 0x2C);
    *(u32 *) (sp18 + 0x24) = 0xF70;
    *(u32 *) (sp18) = (u32) var_r26;
    *(u8 *) (sp18 + 0x20) = 1;
    *(f32 *) (sp18 + 0x4) = M2C_FIELD(arg0, f32 *, 0x140);
    *(f32 *) (sp18 + 0x8) = M2C_FIELD(arg0, f32 *, 0x144);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x148);
    *(f32 *) (sp18 + 0xC) = temp_f1_2;
    *(f32 *) (sp18 + 0x10) = (f32) *(s16 *) temp_r28_2;
    *(s16 *) (sp18 + 0x28) = (s16) temp_r30_2;
    *(u8 *) (sp18 + 0x2A) = temp_r31_2;
    fn_80025264(sp18, temp_f1_2);
    goto block_51;
block_50:
    fn_800CDEF4(0U, (u32) M2C_FIELD(arg0, s32 *, 0x15C), (u32) (u16) M2C_FIELD(arg0, s16 *, 0x160), arg0 + 0x140, arg0 + 0x150, 1U, lbl_803870C8);
block_51:
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
block_52:
    temp_r26_2 = (unsigned char *) (arg0 + 0x40);
    fn_8015D1C4();
    fn_80020318(temp_r26_2 + 0x40);
    fn_8015D484(M2C_FIELD(temp_r26_2, u32 *, 0x54));
    fn_8015D2A4(M2C_FIELD(temp_r26_2, u32 *, 0x50));
    fn_8015D25C(temp_r26_2);
    return;
}
