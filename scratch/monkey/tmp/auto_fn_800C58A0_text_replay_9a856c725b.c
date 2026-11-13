#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80211A30;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE0;
extern f32 lbl_80385B00;
extern const f32 lbl_803891C0;
extern const f32 lbl_803891CC;
extern const f32 lbl_803891D8;
extern const f32 lbl_803891F4;

u32 fn_800C58A0(u32 arg0, f32 farg0) {
    M2C_UNK sp50;
    M2C_UNK sp2C;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_ret;
    s32 temp_r0_2;
    u16 var_r3;
    u16 var_r3_2;
    u32 temp_r0_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 var_r3_3;
    u8 temp_r0;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r3_8;

    temp_ret = fn_8015EFD0((lbl_80385AE0 << 0x10) / 30);
    var_r3_3 = (*( u32 *)(void *)&(temp_ret));
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((lbl_803891F4 * temp_ret) + lbl_803891F4);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((s8) temp_r0 == 2) {
        goto block_10;
    }
    if ((s8) temp_r0 == 0xE) {
        goto block_10;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 9) {
        goto block_4;
    }
    goto block_10;
block_4:
    var_r3_3 = fn_80127DF4(0);
    if ((s32) var_r3_3 == 1) {
        goto block_8;
    }
    if ((s32) var_r3_3 >= 1) {
        goto block_10;
    }
    if ((s32) var_r3_3 >= 0) {
        goto block_9;
    }
    goto block_10;
block_8:
    var_r3_3 = 1;
    M2C_FIELD(arg0, u8 *, 0x4A) = 0U;
    M2C_FIELD(arg0, u8 *, 0x48) = 1U;
    M2C_FIELD(arg0, s32 *, 0x70) = 1;
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    goto block_10;
block_9:
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
block_10:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((u32) temp_r0_2 > 0xEU) {
        goto block_97;
    }
    var_r3_3 = (u32) &jumptable_8025A66C;
    switch (*((u32) (u8 *)&jumptable_8025A66C + (temp_r0_2 * 4))); /* switch 1; unable to parse jump table */
case 0:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1;
    if (!(temp_f1 < lbl_803891CC)) {
        goto block_97;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 5;
    return (u32) &jumptable_8025A66C;
case 5:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
    temp_r3 = fn_801292EC((s32) arg0, (s32) &lbl_80211A30, M2C_FIELD(arg0, s32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x40), (s32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3;
case 6:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
    temp_r3_2 = fn_80128378(arg0, (u32) &lbl_80211A30, (u32) M2C_FIELD(arg0, s32 *, 0x38), (u32) M2C_FIELD(arg0, s32 *, 0x40), (u32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3_2;
case 3:                                             /* switch 1 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x10U;
    temp_r3_3 = fn_80129BE4((s32) arg0, (s32) fn_800C67CC);
    M2C_FIELD(arg0, s32 *, 0x34) = 8;
    return temp_r3_3;
case 8:                                             /* switch 1 */
    if ((s8) M2C_FIELD(arg0, u8 *, 0x48) == 0) {
        goto block_37;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C) - lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x5C) = temp_f1_2;
    if (temp_f1_2 > lbl_803891CC) {
        goto block_97;
    }
    M2C_FIELD(arg0, u8 *, 0x48) = 0U;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x70) == 0) {
        goto block_97;
    }
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_803891C0;
    temp_r0_3 = fn_8012D398(M2C_FIELD(arg0, s32 *, 0x70)) - 0x19;
    if (temp_r0_3 > 0xEU) {
        goto block_36;
    }
    var_r3_3 = (u32) &jumptable_8025A630;
    switch (*((u32) (u8 *)&jumptable_8025A630 + (temp_r0_3 * 4))); /* switch 2; unable to parse jump table */
case 0:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 1U;
    return (u32) &jumptable_8025A630;
case 1:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 2U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 2U;
case 2:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 3U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 3U;
case 3:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 4U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 4U;
case 4:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 5U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 5U;
case 5:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 6U;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 6:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 7U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 7U;
case 7:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 8U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 8U;
case 8:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 9U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 9U;
case 9:                                             /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
    return (u32) &jumptable_8025A630;
case 10:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
    return (u32) &jumptable_8025A630;
case 11:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xDU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0xDU;
case 13:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x11U;
case 14:                                            /* switch 2 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x12U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x12U;
block_36:
    temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x70) + 0x64;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_4;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_4;
block_37:
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_97;
    }
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((s8) temp_r0_4 == 0xB) {
        goto block_47;
    }
    if ((s8) temp_r0_4 >= 0xB) {
        goto block_42;
    }
    if ((s8) temp_r0_4 == 1) {
        goto block_44;
    }
    goto block_49;
block_42:
    if ((s8) temp_r0_4 == 0x10) {
        goto block_48;
    }
    goto block_49;
block_44:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x4B) == 0) {
        goto block_46;
    }
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xBU;
    M2C_FIELD(arg0, s32 *, 0x34) = 6;
    return 0xBU;
block_46:
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xAU;
    M2C_FIELD(arg0, u8 *, 0x49) = 0U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 0U;
block_47:
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xCU;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xC;
    return (u32) &jumptable_8025A66C;
block_48:
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x11U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x11U;
block_49:
    temp_r3_5 = M2C_FIELD(arg0, u8 *, 0x4A) + 0xC8;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_5;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_5;
case 9:                                             /* switch 1 */
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_78;
    }
    var_r3 = M2C_FIELD(arg0, u16 *, 0x4C);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        goto block_53;
    }
    var_r3 = fn_8018A7C0((u32) var_r3, (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp50, lbl_803891D8);
block_53:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        goto block_67;
    }
    temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((s8) temp_r0_5 == 0xA) {
        goto block_63;
    }
    if ((s8) temp_r0_5 >= 0xA) {
        goto block_58;
    }
    if ((s8) temp_r0_5 == 6) {
        goto block_62;
    }
    goto block_66;
block_58:
    if ((s8) temp_r0_5 == 0xF) {
        goto block_65;
    }
    if ((s8) temp_r0_5 >= 0xF) {
        goto block_66;
    }
    if ((s8) temp_r0_5 >= 0xE) {
        goto block_64;
    }
    goto block_66;
block_62:
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xFU;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
block_63:
    M2C_FIELD(arg0, s32 *, 0x34) = 6;
    return (u32) var_r3;
block_64:
    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
    return (u32) var_r3;
block_65:
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
    return (u32) var_r3;
block_66:
    temp_r3_6 = M2C_FIELD(arg0, u8 *, 0x4A) + 0x12C;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_6;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_6;
block_67:
    temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((s8) temp_r0_6 == 0xA) {
        goto block_75;
    }
    if ((s8) temp_r0_6 >= 0xA) {
        goto block_71;
    }
    if ((s8) temp_r0_6 == 6) {
        goto block_75;
    }
    goto block_77;
block_71:
    if ((s8) temp_r0_6 == 0xF) {
        goto block_75;
    }
    if ((s8) temp_r0_6 >= 0xF) {
        goto block_77;
    }
    if ((s8) temp_r0_6 >= 0xE) {
        goto block_76;
    }
    goto block_77;
block_75:
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
block_76:
    M2C_FIELD(arg0, s32 *, 0x34) = 5;
    return (u32) var_r3;
block_77:
    temp_r3_7 = M2C_FIELD(arg0, u8 *, 0x4A) + 0x190;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_7;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_7;
block_78:
    if (fn_800A0984(0U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) {
        goto block_80;
    }
    var_r3_3 = fn_800A0984(0U, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    if (var_r3_3 == 0) {
        goto block_97;
    }
block_80:
    var_r3_2 = M2C_FIELD(arg0, u16 *, 0x4C);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        goto block_82;
    }
    var_r3_2 = fn_8018A7C0((u32) var_r3_2, (u32) M2C_FIELD(arg0, u16 *, 0x50), 0U, 0U, (u32) &sp2C, lbl_803891D8);
block_82:
    M2C_FIELD(arg0, u8 *, 0x49) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x49));
    return (u32) var_r3_2;
case 10:                                            /* switch 1 */
    var_r3_3 = (u32) &lbl_8029A8B0;
    if (!(M2C_FIELD((u32) &lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_97;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        goto block_86;
    }
    fn_8018A7C0((u32) M2C_FIELD(arg0, u16 *, 0x4C), (u32) M2C_FIELD(arg0, u16 *, 0x4E), 0U, 0U, (u32) &sp8, lbl_803891D8);
block_86:
    temp_r0_7 = M2C_FIELD(arg0, u8 *, 0x4A);
    if ((u32) (s8) temp_r0_7 > 0x13U) {
        goto block_91;
    }
    switch ((s8) temp_r0_7);                        /* switch 3; jump table: jumptable_8025A5E0 */
case 2:                                             /* switch 3 */
case 3:                                             /* switch 3 */
case 4:                                             /* switch 3 */
case 5:                                             /* switch 3 */
case 7:                                             /* switch 3 */
case 8:                                             /* switch 3 */
case 9:                                             /* switch 3 */
case 13:                                            /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0xEU;
    M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    M2C_FIELD(arg0, s32 *, 0x34) = 9;
    return 1U;
case 18:                                            /* switch 3 */
    M2C_FIELD(arg0, u8 *, 0x4A) = 0x13U;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return 0x13U;
case 17:                                            /* switch 3 */
case 19:                                            /* switch 3 */
    M2C_FIELD(arg0, s32 *, 0x34) = 5;
    return (u32) &jumptable_8025A5E0;
case 0:                                             /* switch 3 */
case 1:                                             /* switch 3 */
case 6:                                             /* switch 3 */
case 10:                                            /* switch 3 */
case 11:                                            /* switch 3 */
case 12:                                            /* switch 3 */
case 14:                                            /* switch 3 */
case 15:                                            /* switch 3 */
case 16:                                            /* switch 3 */
block_91:
    temp_r3_8 = M2C_FIELD(arg0, u8 *, 0x4A) + 0x1F4;
    M2C_FIELD(arg0, u8 *, 0x4A) = temp_r3_8;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xA;
    return (u32) temp_r3_8;
case 12:                                            /* switch 1 */
    fn_8001B3F4();
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) lbl_803891CC;
    M2C_FIELD(arg0, s32 *, 0x34) = 0xD;
case 13:                                            /* switch 1 */
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x58) + lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x58) = temp_f1_3;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_3 == lbl_803891C0) {
        goto block_95;
    }
    var_r3_3 = (u32) &lbl_8029A8B0;
    if (!(M2C_FIELD((u32) &lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_97;
    }
block_95:
    M2C_FIELD(arg0, s32 *, 0x34) = 0xE;
case 14:                                            /* switch 1 */
    fn_8003CE84((u32) &lbl_802B2900, arg0);
    var_r3_3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
case 1:                                             /* switch 1 */
case 2:                                             /* switch 1 */
case 4:                                             /* switch 1 */
case 7:                                             /* switch 1 */
case 11:                                            /* switch 1 */
case 12:                                            /* switch 2 */
block_97:
    return var_r3_3;
}