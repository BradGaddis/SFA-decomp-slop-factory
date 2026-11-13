#include "types.h"

extern M2C_UNK fn_80011798();                              /* extern */
extern M2C_UNK memcpy();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80211A30;
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE0;
extern f32 lbl_80385B00;
extern const f32 lbl_803891C0;
extern const f32 lbl_803891CC;
extern const f32 lbl_803891D8;
extern const f32 lbl_803891F4;

u32 fn_800C5F74(u32 arg0, f32 farg0) {
    M2C_UNK sp50;
    M2C_UNK sp2C;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r4_2;
    u16 var_r3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r4_3;
    u8 var_r3_2;

    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((lbl_803891F4 * fn_8015EFD0((lbl_80385AE0 << 0x10) / 30)) + lbl_803891F4);
    var_r3_2 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((s8) var_r3_2 == 2) {
        goto block_15;
    }
    if ((s8) var_r3_2 == 0xE) {
        goto block_15;
    }
    if ((s8) var_r3_2 == 0x17) {
        goto block_15;
    }
    if ((s8) var_r3_2 == 7) {
        goto block_15;
    }
    if ((s8) var_r3_2 == 8) {
        goto block_15;
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r4 != 9) {
        goto block_7;
    }
    if ((s8) var_r3_2 != 3) {
        goto block_9;
    }
block_7:
    if (temp_r4 != 0xA) {
        goto block_15;
    }
    if ((s8) var_r3_2 != 0x11) {
        goto block_15;
    }
block_9:
    var_r3_2 = fn_80127DF4(0);
    if ((s32) var_r3_2 == 1) {
        goto block_13;
    }
    if ((s32) var_r3_2 >= 1) {
        goto block_15;
    }
    if ((s32) var_r3_2 >= 0) {
        goto block_14;
    }
    goto block_15;
block_13:
    var_r3_2 = 1;
    M2C_FIELD(arg0, u8 *, 0x4A) = 0U;
    M2C_FIELD(arg0, u8 *, 0x48) = 1U;
    M2C_FIELD(arg0, s32 *, 0x70) = 1;
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    goto block_15;
block_14:
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
block_15:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((u32) temp_r0 > 0xEU) {
        goto block_101;
    }
    var_r3_2 = (u8) &jumptable_8025A884;
    switch (*((u8) (u8 *)&jumptable_8025A884 + (temp_r0 * 4))); /* switch 1; unable to parse jump table */
case 0:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1;
    if (!(temp_f1 < lbl_803891CC)) {
        goto block_101;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    return (u32) (u8) &jumptable_8025A884;
case 1:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
    temp_r3 = fn_8012BAC4((s32) arg0, (s32) &lbl_80211A30, M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), (s32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3;
case 2:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
    temp_r3_2 = fn_8012A2DC(arg0, (u32) &lbl_80211A30, M2C_FIELD(arg0, u32 *, 0x38), (u32) M2C_FIELD(arg0, s32 *, 0x40), (u32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3_2;
case 3:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
    temp_r3_3 = fn_80129BE4((s32) arg0, (s32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3_3;
case 4:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x19U;
    temp_r3_4 = fn_80127E34((s32) arg0, (s32) &lbl_80211A30, (s32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3_4;
case 8:                                             /* switch 1 */
    if ((s8) M2C_FIELD(arg0, u8 *, 0x48) == 0) {
        goto block_50;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1_2;
    if (temp_f1_2 > lbl_803891CC) {
        goto block_101;
    }
    M2C_FIELD(arg0, u8 *, 0x48) = 0U;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x70) == 0) {
        goto block_27;
    }
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_803891C0;
block_27:
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x70);
    if ((u32) temp_r4_2 > 0x15U) {
        goto block_49;
    }
    var_r3_2 = (u8) &jumptable_8025A82C;
    switch (*((u8) (u8 *)&jumptable_8025A82C + (temp_r4_2 * 4))); /* switch 2; unable to parse jump table */
case 1:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 2U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 2:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 3U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 3:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 4U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 4:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 5U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 5:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 6U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 7:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
    M2C_FIELD(arg0, u8 *, 0x49) = 0U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 9U;
case 8:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xAU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) (u8) &jumptable_8025A82C;
case 9:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
    return (u32) (u8) &jumptable_8025A82C;
case 10:                                            /* switch 2 */
    M2C_FIELD(&lbl_802995E0, s8 *, 2) = 1;
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
    return (u32) &lbl_802995E0;
case 11:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xDU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0xDU;
case 12:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
    return (u32) (u8) &jumptable_8025A82C;
case 13:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x11U;
case 14:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x12U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x12U;
case 15:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x14U;
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return 0x14U;
case 16:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x15U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xB;
    return 0x15U;
case 17:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x16U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x16U;
case 18:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x18U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 19:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x19U;
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return 0x19U;
case 20:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x1AU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x1AU;
case 21:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x1BU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x1BU;
case 6:                                             /* switch 2 */
block_49:
    temp_r3_5 = temp_r4_2 + 0x64;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_5;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_5;
block_50:
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_101;
    }
    temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((u32) (s8) temp_r4_3 > 0x19U) {
        goto block_58;
    }
    switch ((s8) temp_r4_3);                        /* switch 3; jump table: jumptable_8025A7C4 */
case 1:                                             /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
    M2C_FIELD(arg0, u8 *, 0x49) = 0U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 9U;
case 11:                                            /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
    return (u32) &jumptable_8025A7C4;
case 16:                                            /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x11U;
case 20:                                            /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x15U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xB;
    return 0x15U;
case 25:                                            /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x1AU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x1AU;
case 0:                                             /* switch 3 */
case 2:                                             /* switch 3 */
case 3:                                             /* switch 3 */
case 4:                                             /* switch 3 */
case 5:                                             /* switch 3 */
case 6:                                             /* switch 3 */
case 7:                                             /* switch 3 */
case 8:                                             /* switch 3 */
case 9:                                             /* switch 3 */
case 10:                                            /* switch 3 */
case 12:                                            /* switch 3 */
case 13:                                            /* switch 3 */
case 14:                                            /* switch 3 */
case 15:                                            /* switch 3 */
case 17:                                            /* switch 3 */
case 18:                                            /* switch 3 */
case 19:                                            /* switch 3 */
case 21:                                            /* switch 3 */
case 22:                                            /* switch 3 */
case 23:                                            /* switch 3 */
case 24:                                            /* switch 3 */
block_58:
    temp_r3_6 = (s8) temp_r4_3 + 0xC8;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_6;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_6;
case 9:                                             /* switch 1 */
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_78;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        goto block_62;
    }
    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp50, lbl_803891D8);
block_62:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        goto block_71;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((u32) (s8) temp_r0_2 > 0x18U) {
        goto block_70;
    }
    switch ((s8) temp_r0_2);                        /* switch 4; jump table: jumptable_8025A760 */
case 9:                                             /* switch 4 */
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
    return (u32) &jumptable_8025A760;
case 14:                                            /* switch 4 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 6:                                             /* switch 4 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xFU;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 15:                                            /* switch 4 */
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
    return (u32) &jumptable_8025A760;
case 24:                                            /* switch 4 */
    M2C_FIELD(arg0, s32 *, 0x34) = 4;
    return (u32) &jumptable_8025A760;
case 0:                                             /* switch 4 */
case 1:                                             /* switch 4 */
case 2:                                             /* switch 4 */
case 3:                                             /* switch 4 */
case 4:                                             /* switch 4 */
case 5:                                             /* switch 4 */
case 7:                                             /* switch 4 */
case 8:                                             /* switch 4 */
case 10:                                            /* switch 4 */
case 11:                                            /* switch 4 */
case 12:                                            /* switch 4 */
case 13:                                            /* switch 4 */
case 16:                                            /* switch 4 */
case 17:                                            /* switch 4 */
case 18:                                            /* switch 4 */
case 19:                                            /* switch 4 */
case 20:                                            /* switch 4 */
case 21:                                            /* switch 4 */
case 22:                                            /* switch 4 */
case 23:                                            /* switch 4 */
block_70:
    M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
    return -1U;
block_71:
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((u32) (s8) temp_r0_3 > 0x18U) {
        goto block_77;
    }
    switch ((s8) temp_r0_3);                        /* switch 5; jump table: jumptable_8025A6FC */
case 2:                                             /* switch 5 */
case 3:                                             /* switch 5 */
case 4:                                             /* switch 5 */
case 5:                                             /* switch 5 */
case 8:                                             /* switch 5 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 7U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 7U;
case 6:                                             /* switch 5 */
case 9:                                             /* switch 5 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 14:                                            /* switch 5 */
case 15:                                            /* switch 5 */
case 23:                                            /* switch 5 */
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    return (u32) &jumptable_8025A6FC;
case 24:                                            /* switch 5 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x17U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 0:                                             /* switch 5 */
case 1:                                             /* switch 5 */
case 7:                                             /* switch 5 */
case 10:                                            /* switch 5 */
case 11:                                            /* switch 5 */
case 12:                                            /* switch 5 */
case 13:                                            /* switch 5 */
case 16:                                            /* switch 5 */
case 17:                                            /* switch 5 */
case 18:                                            /* switch 5 */
case 19:                                            /* switch 5 */
case 20:                                            /* switch 5 */
case 21:                                            /* switch 5 */
case 22:                                            /* switch 5 */
block_77:
    M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
    return -1U;
block_78:
    if (fn_800A0984(0U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) {
        goto block_80;
    }
    var_r3_2 = fn_800A0984(0U, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    if (var_r3_2 == 0) {
        goto block_101;
    }
block_80:
    var_r3 = M2C_FIELD(arg0, u16 *, 0x4C);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        goto block_82;
    }
    var_r3 = fn_8018A7C0((u32) var_r3, (u32) M2C_FIELD(arg0, u16 *, 0x50), 0U, 0U, (u32) &sp2C, lbl_803891D8);
block_82:
    M2C_FIELD(arg0, u8 *, 0x49) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x49));
    return (u32) var_r3;
case 10:                                            /* switch 1 */
    var_r3_2 = (u8) &lbl_8029A8B0;
    if (!(M2C_FIELD((u8) &lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_101;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        goto block_86;
    }
    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp8, lbl_803891D8);
block_86:
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((u32) ((s8) temp_r0_4 - 7) > 0x14U) {
        goto block_94;
    }
    switch ((s8) temp_r0_4);                        /* switch 6; jump table: jumptable_8025A6A8 */
case 7:                                             /* switch 6 */
case 19:                                            /* switch 6 */
case 26:                                            /* switch 6 */
case 27:                                            /* switch 6 */
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    return (u32) &jumptable_8025A6A8;
case 10:                                            /* switch 6 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 13:                                            /* switch 6 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 17:                                            /* switch 6 */
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
    return (u32) &jumptable_8025A6A8;
case 18:                                            /* switch 6 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x13U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x13U;
case 22:                                            /* switch 6 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x17U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 8:                                             /* switch 6 */
case 9:                                             /* switch 6 */
case 11:                                            /* switch 6 */
case 12:                                            /* switch 6 */
case 14:                                            /* switch 6 */
case 15:                                            /* switch 6 */
case 16:                                            /* switch 6 */
case 20:                                            /* switch 6 */
case 21:                                            /* switch 6 */
case 23:                                            /* switch 6 */
case 24:                                            /* switch 6 */
case 25:                                            /* switch 6 */
block_94:
    M2C_FIELD(arg0, u8 *, 0x4A) = -1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
    return -1U;
case 11:                                            /* switch 1 */
    memcpy(M2C_FIELD(arg0, u32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40));
    fn_80011798();
    M2C_FIELD(&lbl_802995E0, s8 *, 2) = 1;
    fn_8001B3F4();
case 12:                                            /* switch 1 */
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) lbl_803891CC;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xD;
case 13:                                            /* switch 1 */
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x58) + lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x58) = temp_f1_3;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_3 == lbl_803891C0) {
        goto block_99;
    }
    var_r3_2 = (u8) &lbl_8029A8B0;
    if (!(M2C_FIELD((u8) &lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_101;
    }
block_99:
    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
case 14:                                            /* switch 1 */
    fn_8003CE84((u32) &lbl_802B2900, arg0);
    var_r3_2 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
case 5:                                             /* switch 1 */
case 6:                                             /* switch 1 */
case 7:                                             /* switch 1 */
case 0:                                             /* switch 2 */
block_101:
    return (u32) var_r3_2;
}