#include "types.h"

M2C_UNK fn_80159320();                              /* extern */
M2C_UNK fn_8015AD10(u32);                           /* extern */
M2C_UNK fn_8015C1AC(M2C_UNK, M2C_UNK);              /* extern */
extern f32 lbl_8038AA50;
extern __GXData * void;
__declspec(section ".data") extern M2C_UNK lbl_80269FC0;
__declspec(section ".data") extern M2C_UNK lbl_8026A360;
__declspec(section ".data") extern M2C_UNK lbl_8026A450;
__declspec(section ".data") extern M2C_UNK lbl_8026A48C;
__declspec(section ".data") extern M2C_UNK lbl_8026A504;
extern const s32 lbl_8038AA54;
extern const s32 lbl_8038AA58;
extern const s32 lbl_8038AA5C;
extern const f32 lbl_8038AA60;
extern const f32 lbl_8038AA64;

    extern M2C_UNK fn_8015539C;
    extern M2C_UNK fn_801552A0;
void __GXInitGX(void) {
    M2C_UNK sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    u32 var_r31_2;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r30;
    s32 temp_r3;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r31;
    u16 temp_r4;
    f32 sp4C;
    u32 var_r4;

    *((s32 *) &sp28) = lbl_8038AA54;
    sp24 = lbl_8038AA58;
    sp20 = lbl_8038AA5C;
    temp_r3 = VIGetTvFormat();
    if (temp_r3 != 2) {
        if (temp_r3 < 2) {
            if (temp_r3 != 0) {
                if (temp_r3 < 0) {
                    goto block_11;
                }
                var_r30 = &lbl_8026A48C;
            } else {
                var_r30 = &lbl_8026A360;
            }
        } else if (temp_r3 != 5) {
block_11:
            var_r30 = &lbl_8026A360;
        } else {
            var_r30 = &lbl_8026A504;
        }
    } else {
        var_r30 = &lbl_8026A450;
    }
    sp1C = sp28;
    fn_80158D98((u32) &sp1C, 0xFFFFFFU);
    fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
    fn_801577B0(1, 1, 5, 0x3C, 0, 0x7D);
    fn_801577B0(2, 1, 6, 0x3C, 0, 0x7D);
    fn_801577B0(3, 1, 7, 0x3C, 0, 0x7D);
    fn_801577B0(4, 1, 8, 0x3C, 0, 0x7D);
    fn_801577B0(5, 1, 9, 0x3C, 0, 0x7D);
    fn_801577B0(6, 1, 0xA, 0x3C, 0, 0x7D);
    fn_801577B0(7, 1, 0xB, 0x3C, 0, 0x7D);
    fn_80157A30(1);
    fn_801571C0();
    fn_801577A0();
    var_r29 = 9;
    do {
        fn_8015775C(var_r29, __GXData, 0);
        var_r29 += 1;
    } while ((u32) var_r29 <= 0x18U);
    var_r29_2 = 0;
    do {
        fn_80157454(var_r29_2, (u8 *)&lbl_80269FC0 + 0x80);
        var_r29_2 += 1;
    } while ((u32) var_r29_2 < 8U);
    fn_80158530(6, 0);
    fn_80158570(6, 0);
    fn_801585B0(0, 0, 0);
    fn_801585B0(1, 0, 0);
    fn_801585B0(2, 0, 0);
    fn_801585B0(3, 0, 0);
    fn_801585B0(4, 0, 0);
    fn_801585B0(5, 0, 0);
    fn_801585B0(6, 0, 0);
    fn_801585B0(7, 0, 0);
    sp2C = lbl_8038AA60;
    sp30 = lbl_8038AA50;
    sp34 = lbl_8038AA50;
    sp38 = lbl_8038AA50;
    sp3C = lbl_8038AA50;
    sp40 = lbl_8038AA60;
    sp44 = lbl_8038AA50;
    sp48 = lbl_8038AA50;
    sp4C = lbl_8038AA50;
    sp50 = lbl_8038AA50;
    sp54 = lbl_8038AA60;
    sp58 = lbl_8038AA50;
    GXLoadPosMtxImm((s32) &sp2C, 0);
    GXLoadNrmMtxImm((s32) &sp2C, 0);
    GXSetCurrentMtx(0);
    fn_8015BE64((u32) &sp2C, 0x7DU, 0U, M2C_BITWISE(f32, fn_8015BE64((u32) &sp2C, 0x3CU, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    GXSetViewport(0x43300000, (s32) M2C_FIELD(var_r30, u16 *, 4), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015BD04(((s32)0), ((s32)0));
    fn_80158620(0);
    fn_801585F8(2);
    GXSetClipMode(0);
    GXSetScissor(0, 0, (s32) M2C_FIELD(var_r30, u16 *, 4), (s32) M2C_FIELD(var_r30, u16 *, 6));
    fn_8015C0C0(0U, 0U);
    fn_8015983C(0);
    fn_80159878(4, 0, 0, 1, 0, 0, 2);
    sp18 = sp24;
    fn_8015966C(4U);
    sp14 = sp20;
    fn_80159754(4U);
    fn_80159878(5, 0, 0, 1, 0, 0, 2);
    sp10 = sp24;
    fn_8015966C(5U);
    spC = sp20;
    fn_80159754(5U);
    fn_8015A218();
    fn_8015A260((s32) fn_801552A0);
    fn_8015A274((s32) fn_8015539C);
    fn_80159B4C(&sp5C, (u8 *)&lbl_80269FC0 + 0x60, 4, 4, 3, 0, 0, 0);
    fn_8015A098(&sp5C, 0);
    fn_8015A098(&sp5C, 1);
    fn_8015A098(&sp5C, 2);
    fn_8015A098(&sp5C, 3);
    fn_8015A098(&sp5C, 4);
    fn_8015A098(&sp5C, 5);
    fn_8015A098(&sp5C, 6);
    fn_8015A098(&sp5C, 7);
    fn_8015B244(0, 0, 0, 4);
    fn_8015B244(1, 1, 1, 4);
    fn_8015B244(2, 2, 2, 4);
    fn_8015B244(3, 3, 3, 4);
    fn_8015B244(4, 4, 4, 4);
    fn_8015B244(5, 5, 5, 4);
    fn_8015B244(6, 6, 6, 4);
    fn_8015B244(7, 7, 7, 4);
    fn_8015B244(8, 0xFF, 0xFF, 0xFF);
    fn_8015B244(9, 0xFF, 0xFF, 0xFF);
    fn_8015B244(0xA, 0xFF, 0xFF, 0xFF);
    fn_8015B244(0xB, 0xFF, 0xFF, 0xFF);
    fn_8015B244(0xC, 0xFF, 0xFF, 0xFF);
    fn_8015B244(0xD, 0xFF, 0xFF, 0xFF);
    fn_8015B244(0xE, 0xFF, 0xFF, 0xFF);
    fn_8015B244(0xF, 0xFF, 0xFF, 0xFF);
    GXSetNumTevStages(1);
    fn_8015ADB0(0U);
    fn_8015B174(7, 0, 0, 7, 0);
    fn_8015B1B8(0, 0x11, 0);
    var_r31 = 0;
    do {
        fn_8015AFF4(var_r31, 6);
        fn_8015B050(var_r31, 0);
        GXSetTevSwapMode(var_r31, 0, 0);
        var_r31 += 1;
    } while ((u32) var_r31 < 0x10U);
    fn_8015B0F4(0, 0, 1, 2, 3);
    fn_8015B0F4(1, 0, 0, 0, 3);
    fn_8015B0F4(2, 1, 1, 1, 3);
    fn_8015B0F4(3, 2, 2, 2, 3);
    var_r31_2 = 0U;
    do {
        fn_8015AD10(var_r31_2);
        var_r31_2 += 1;
    } while (var_r31_2 < 0x10U);
    fn_8015ACEC(0U);
    fn_8015AABC(0U, 0U, 0U);
    fn_8015AABC(1U, 0U, 0U);
    fn_8015AABC(2U, 0U, 0U);
    fn_8015AABC(3U, 0U, 0U);
    sp8 = sp24;
    fn_8015B408(0U, (u32) &sp8, lbl_8038AA50, lbl_8038AA60, lbl_8038AA64, lbl_8038AA60, ((s32)0));
    GXSetFogRangeAdj(0, 0, NULL);
    fn_8015B8F0(0U, 4U, 5U, 0U, ((s32)0));
    fn_8015B944(1);
    fn_8015B970(1);
    fn_8015B99C(1U, 3U, 1U);
    GXSetZCompLoc(1);
    fn_8015BAD8(1);
    GXSetDstAlpha(0, 0);
    fn_8015BA04(0U, 0U);
    GXSetFieldMask(1, 1);
    if ((s32) M2C_FIELD(var_r30, u16 *, 0x10) == (s32) (M2C_FIELD(var_r30, u16 *, 8) * 2)) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    fn_8015BB78((u32) M2C_FIELD(var_r30, u8 *, 0x18), var_r4);
    fn_801587BC(0U, 0U, (u32) M2C_FIELD(var_r30, u16 *, 4), (u32) M2C_FIELD(var_r30, u16 *, 6), ((s32)0));
    fn_801588B4((u32) M2C_FIELD(var_r30, u16 *, 4));
    temp_r4 = M2C_FIELD(var_r30, u16 *, 8);
    fn_80158A3C(3U, (u32) (u64) fn_80158CCC(0x43300000U, (u32) temp_r4, ((s32)0), ((s32)0), ((s32)0), (f32) temp_r4 / (f32) M2C_FIELD(var_r30, u16 *, 6)), ((s32)0));
    fn_80158E10((u32) M2C_FIELD(var_r30, u8 *, 0x19), (u32) (var_r30 + 0x1A), 1U);
    fn_80159018(0U);
    fn_80158A18(0U);
    fn_80159320();
    fn_80158098(1U);
    fn_8015801C(1U);
    fn_801580D4(0U);
    fn_80158034(0U, 0U, 1U, 0xFU, ((s32)0), ((s32)0));
    fn_80157FE8(7U, 0U);
    fn_80157FFC(1U);
    fn_801580B0(0U, 0U);
    fn_801580EC(1U, 7U, 1U);
    fn_8015C1AC(0x23, 0x16);
    GXClearGPMetric();
}
