#include "types.h"

typedef struct Pair8 {
    s32 a;
    s32 b;
} Pair8;

M2C_UNK fn_18_1308(void *);                         /* extern */
extern M2C_UNK fn_800C25B8();
M2C_UNK fn_800C29C4();                              /* extern */
void fn_800FCD0C(s32);
void fn_800FCC9C(f32);
void fn_800D27A8(Pair8 *, f32);
void fn_800D1780(Pair8 *, s32, s32, s32, s32, s32);
void fn_800D235C(Pair8 *, f32);
__declspec(section ".data") extern f32 lbl_18_rodata_70;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
__declspec(section ".data") extern f32 lbl_18_rodata_94;
__declspec(section ".data") extern const f32 lbl_18_rodata_98;
__declspec(section ".data") extern f32 lbl_18_rodata_9C;
__declspec(section ".data") extern f32 lbl_18_rodata_A0;
__declspec(section ".data") extern f32 lbl_18_rodata_A4;
__declspec(section ".data") extern f32 lbl_18_rodata_A8;
__declspec(section ".data") extern f32 lbl_18_rodata_AC;
__declspec(section ".data") extern f32 lbl_18_rodata_B0;
extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_803861F0;

void fn_18_AD8(u8 *arg0) {
    Pair8 sp18;
    Pair8 sp10;
    Pair8 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    s32 temp_r0_2;
    s32 var_r3;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r6;
    u32 temp_r8;
    u8 temp_r0_4;
    u8 temp_r4_2;
    void *temp_r4;
    f32 *var_p;
    void *temp_r7;
    M2C_UNK var_r30;

    if ((u8) M2C_FIELD(arg0, u8 *, 0x108) == 0) {
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + lbl_80385B08);
    } else {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
    }
    temp_r4 = M2C_FIELD(arg0, void **, 0xC0);
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0) == (u32) M2C_FIELD(arg0, u32 *, 0xC4)) {
        M2C_FIELD(arg0, f32 *, 0xC8) = (f32) M2C_FIELD(temp_r4, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0xCC) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), f32 *, 0x88);
        M2C_FIELD(arg0, u8 *, 0xD5) = 1U;
    } else {
        M2C_FIELD(arg0, u8 *, 0xD5) = 0U;
    }
    fn_18_1308(arg0);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) ((M2C_FIELD(arg0, f32 *, 0x104) * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x100));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (lbl_18_rodata_90 * M2C_FIELD(arg0, f32 *, 0x100));
    if ((u8) M2C_FIELD(arg0, u8 *, 0x120) != 0) {
        fn_800FCD0C(1);
        fn_800FCC9C((f32) M2C_FIELD(arg0, s32 *, 0x124) / (f32) M2C_FIELD(arg0, s32 *, 0x128));
    }
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 0x18, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
    *((Pair8 *) &sp18) = *((Pair8 *) &lbl_803861F0);
    fn_800D27A8(&sp18, M2C_FIELD(arg0, f32 *, 0xF4));
    *((Pair8 *) &sp10) = *((Pair8 *) &lbl_803861F0);
    fn_800D1780(&sp10, 0xFF, 0xFF, 0xFF, (s32) (lbl_18_rodata_94 * M2C_FIELD(arg0, f32 *, 0xF8)), -1);
    *((Pair8 *) &sp8) = *((Pair8 *) &lbl_803861F0);
    fn_800D235C(&sp8, M2C_FIELD(arg0, f32 *, 0xFC));
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) && ((u8) M2C_FIELD(arg0, u8 *, 0xD5) != 0) && (temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x132), ((temp_r4_2 == 0) != 0)) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), s16 *, 0x268) > 0)) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x108) != 0) {
            if (!temp_r4_2) {
                fn_8001D1FC();
                fn_800C29C4();
                fn_800C25B8(0x5BA);
                M2C_FIELD(arg0, u8 *, 0x132) = 1U;
            }
        } else {
            if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) != 0) {
                fn_800C25B8(0x592);
                fn_800C25B8(0x593);
                fn_800C25B8(0x594);
                fn_800C25B8(0x596);
                fn_800C25B8(0x597);
                M2C_FIELD(arg0, u8 *, 0x12C) = 0U;
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x12D) != 0) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x140) != 0) {
                    temp_r0 = M2C_FIELD(arg0, u32 *, 0x140) % 10;
                    switch (temp_r0) {              /* switch 1 */
                    case 0:                         /* switch 1 */
                        fn_800C25B8(0x5BF);
                        fn_800C25B8(0x5C0);
                        fn_800C25B8(0x5C1);
                        break;
                    case 2:                         /* switch 1 */
                        fn_800C25B8(0x5C2);
                        fn_800C25B8(0x5C3);
                        break;
                    case 4:                         /* switch 1 */
                        fn_800C25B8(0x5C4);
                        fn_800C25B8(0x5C5);
                        break;
                    case 6:                         /* switch 1 */
                        fn_800C25B8(0x5C6);
                        fn_800C25B8(0x5C7);
                        break;
                    case 8:                         /* switch 1 */
                        fn_800C25B8(0x5C8);
                        fn_800C25B8(0x5C9);
                        fn_800C25B8(0x5CA);
                        fn_800C25B8(0x5CC);
                        break;
                    }
                }
                M2C_FIELD(arg0, u32 *, 0x140) = (u32) (M2C_FIELD(arg0, u32 *, 0x140) + 1);
                M2C_FIELD(arg0, u8 *, 0x12D) = 0U;
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x12E) != 0) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x144) == 0) {
                    fn_800C25B8(0x5A7);
                } else {
                    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x144) % 3;
                    switch (temp_r0_2) {            /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        fn_800C25B8(0x5A8);
                        break;
                    case 1:                         /* switch 2 */
                        fn_800C25B8(0xA6);
                        break;
                    case 2:                         /* switch 2 */
                        fn_800C25B8(0x5A9);
                        break;
                    }
                }
                M2C_FIELD(arg0, u32 *, 0x144) = (u32) (M2C_FIELD(arg0, u32 *, 0x144) + 1);
                M2C_FIELD(arg0, u8 *, 0x12E) = 0U;
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x12F) != 0) {
                temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x148) % 10;
                switch ((s32) temp_r0_3) {                /* switch 3 */
                case 0:                             /* switch 3 */
                    fn_800C25B8(0x5BB);
                    break;
                case 2:                             /* switch 3 */
                    fn_800C25B8(0x5BC);
                    break;
                case 4:                             /* switch 3 */
                    fn_800C25B8(0x5BD);
                    break;
                case 6:                             /* switch 3 */
                    fn_800C25B8(0x5BE);
                    break;
                case 8:                             /* switch 3 */
                    fn_800C25B8(0x598);
                    fn_800C25B8(0x599);
                    break;
                }
                M2C_FIELD(arg0, s32 *, 0x148) = (s32) (M2C_FIELD(arg0, s32 *, 0x148) + 1);
                M2C_FIELD(arg0, u8 *, 0x12F) = 0U;
            }
            temp_r6 = M2C_FIELD(arg0, u32 *, 0x14C);
            if (temp_r6 < 4U) {
                temp_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x124) / (f32) M2C_FIELD(arg0, s32 *, 0x128);
                switch ((s32) temp_r6) {            /* switch 4; irregular */
                case 0:                             /* switch 4 */
                    if (temp_f1 < lbl_18_rodata_98) {
                        fn_800C25B8(0x59F);
                        fn_800C25B8(0x5A0);
                        M2C_FIELD(arg0, u32 *, 0x14C) = (u32) (M2C_FIELD(arg0, u32 *, 0x14C) + 1);
                    }
                    break;
                case 1:                             /* switch 4 */
                    if (temp_f1 < lbl_18_rodata_9C) {
                        fn_800C25B8(0x5A1);
                        fn_800C25B8(0x5A2);
                        M2C_FIELD(arg0, u32 *, 0x14C) = (u32) (M2C_FIELD(arg0, u32 *, 0x14C) + 1);
                    }
                    break;
                case 2:                             /* switch 4 */
                    if (temp_f1 < lbl_18_rodata_A0) {
                        fn_800C25B8(0x5A3);
                        fn_800C25B8(0x5A4);
                        M2C_FIELD(arg0, u32 *, 0x14C) = (u32) (M2C_FIELD(arg0, u32 *, 0x14C) + 1);
                    }
                    break;
                case 3:                             /* switch 4 */
                    if (temp_f1 < lbl_18_rodata_A4) {
                        fn_800C25B8(0x5A5);
                        fn_800C25B8(0x5A6);
                        M2C_FIELD(arg0, u32 *, 0x14C) = (u32) (M2C_FIELD(arg0, u32 *, 0x14C) + 1);
                    }
                    break;
                }
            }
            temp_r8 = M2C_FIELD(arg0, u32 *, 0x150);
            if (temp_r8 < 3U) {
                temp_r7 = M2C_FIELD(arg0, void **, 0xC0);
                temp_f1_2 = (f32) M2C_FIELD(temp_r7, s16 *, 0x268) / (f32) M2C_FIELD(temp_r7, s16 *, 0x26E);
                switch ((s32) temp_r8) {            /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    if (temp_f1_2 < lbl_18_rodata_A8) {
                        fn_800C25B8(0x5B6);
                        M2C_FIELD(arg0, u32 *, 0x150) = (u32) (M2C_FIELD(arg0, u32 *, 0x150) + 1);
                    }
                    break;
                case 1:                             /* switch 5 */
                    if (temp_f1_2 < lbl_18_rodata_AC) {
                        fn_800C25B8(0x5B7);
                        M2C_FIELD(arg0, u32 *, 0x150) = (u32) (M2C_FIELD(arg0, u32 *, 0x150) + 1);
                    }
                    break;
                case 2:                             /* switch 5 */
                    if (temp_f1_2 < lbl_18_rodata_70) {
                        fn_800C25B8(0x5B8);
                        M2C_FIELD(arg0, u32 *, 0x150) = (u32) (M2C_FIELD(arg0, u32 *, 0x150) + 1);
                    }
                    break;
                }
            }
            if (((u8) M2C_FIELD(arg0, u8 *, 0x130) == 0) && (M2C_FIELD(arg0, s32 *, 0x10C) & 0x4000)) {
                fn_800C25B8(0x59A);
                fn_800C25B8(0x59C);
                M2C_FIELD(arg0, u8 *, 0x130) = 1U;
            }
            if (((u8) M2C_FIELD(arg0, u8 *, 0x130) == 0) && ((u8) M2C_FIELD(arg0, u8 *, 0x131) == 0) && (M2C_FIELD(arg0, f32 *, 0x118) > lbl_18_rodata_B0) && (M2C_FIELD(arg0, s32 *, 0x10C) & 0xFFFFBFFF)) {
                fn_800C25B8(0x59D);
                fn_800C25B8(0x59E);
                M2C_FIELD(arg0, u8 *, 0x131) = 1U;
            }
            {
                f32 var_lim = lbl_18_rodata_74;
                f32 *var_dec = &lbl_80385B08;
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x134);
                if (temp_f2 > var_lim) {
                    M2C_FIELD(arg0, f32 *, 0x134) = (f32) (temp_f2 - *var_dec);
                }
                temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x138);
                if (temp_f2_2 > var_lim) {
                    M2C_FIELD(arg0, f32 *, 0x138) = (f32) (temp_f2_2 - *var_dec);
                }
                temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x13C);
                if (temp_f2_3 > var_lim) {
                    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (temp_f2_3 - *var_dec);
                }
            }
            temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x133);
            if (temp_r0_4 != 0) {
                var_r3 = -1;
                switch ((s32) temp_r0_4) {          /* switch 6; irregular */
                case 1:                             /* switch 6 */
                    var_r3 = 0;
                    var_r30 = 0x5B1;
                    break;
                case 2:                             /* switch 6 */
                    var_r3 = 1;
                    var_r30 = 0x5B5;
                    break;
                case 3:                             /* switch 6 */
                    var_r3 = 2;
                    var_r30 = 0x5B3;
                    break;
                }
                var_p = (f32 *) ((u8 *) arg0 + var_r3 * 4);
                if (var_p[0x4D] <= lbl_18_rodata_74) {
                    var_p[0x4D] = lbl_18_rodata_B0;
                    fn_800C25B8(var_r30);
                }
                M2C_FIELD(arg0, u8 *, 0x133) = 0U;
            }
        }
    }
}
