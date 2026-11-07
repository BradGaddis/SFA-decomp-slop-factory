#include "types.h"

M2C_UNK fn_800C25B8(M2C_UNK);                       /* extern */
M2C_UNK fn_800C29C4();                              /* extern */
__declspec(section ".data") extern f32 lbl_17_rodata_128;
__declspec(section ".data") extern f32 lbl_17_rodata_12C;
__declspec(section ".data") extern f32 lbl_17_rodata_130;
__declspec(section ".data") extern f32 lbl_17_rodata_134;
__declspec(section ".rodata") extern const f32 lbl_17_rodata_C0;
extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;

void fn_17_2964(void *arg0) {
    s32 temp_r0_3;
    s32 temp_r0_7;
    s32 temp_r0_8;
    u32 temp_r0_2;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_9;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u8 temp_r0;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) {
        switch (M2C_FIELD(&lbl_802A2B60, u8 *, 0x177) & 1) {
        case 0:
        temp_r4 = M2C_FIELD(arg0, u32 *, 0x268);
        if ((temp_r4 == 0U) && (M2C_FIELD(arg0, f32 *, 0xC4) > lbl_17_rodata_128)) {
            M2C_FIELD(arg0, u32 *, 0x268) = (u32) (temp_r4 + 1);
            fn_800C25B8(0x2F8);
        }
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x238);
        switch ((s32) temp_r0) {                    /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            fn_800C25B8(0x2DA);
            fn_800FCD0C(1);
            fn_800C25B8(0x14);
            fn_800C25B8(0x2EA);
            fn_800C25B8(0x2DF);
            M2C_FIELD(arg0, u8 *, 0x238) = (u8) (M2C_FIELD(arg0, u8 *, 0x238) + 1);
            return;
        case 1:                                     /* switch 1 */
            if ((u8) M2C_FIELD(arg0, u8 *, 0x239) != 0) {
                M2C_FIELD(arg0, u8 *, 0x239) = 0U;
                M2C_FIELD(arg0, u32 *, 0x244) = (u32) (M2C_FIELD(arg0, u32 *, 0x244) + 1);
                temp_r3 = M2C_FIELD(arg0, u32 *, 0x244);
                if (temp_r3 != 1U) {
                    temp_r0_2 = (temp_r3 - 2) & 7;
                    switch (temp_r0_2) {            /* switch 2 */
                    case 1:                         /* switch 2 */
                    case 3:                         /* switch 2 */
                    case 5:                         /* switch 2 */
                        break;
                    case 0:                         /* switch 2 */
                        fn_800C25B8(0x2DB);
                        break;
                    case 2:                         /* switch 2 */
                        fn_800C25B8(0x2E8);
                        break;
                    case 4:                         /* switch 2 */
                        fn_800C25B8(0x2EA);
                        break;
                    case 6:                         /* switch 2 */
                        fn_800C25B8(0x2F7);
                        break;
                    }
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x23A) != 0) {
                M2C_FIELD(arg0, u8 *, 0x23A) = 0U;
                M2C_FIELD(arg0, u32 *, 0x248) = (u32) (M2C_FIELD(arg0, u32 *, 0x248) + 1);
                temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x248);
                if (temp_r3_2 > 1U) {
                    switch (temp_r3_2) {            /* switch 3 */
                    case 4:                         /* switch 3 */
                    case 6:                         /* switch 3 */
                    case 8:                         /* switch 3 */
                        break;
                    case 3:                         /* switch 3 */
                        fn_800C25B8(0x2F0);
                        break;
                    case 5:                         /* switch 3 */
                        fn_800C25B8(0x2E1);
                        break;
                    case 7:                         /* switch 3 */
                        fn_800C25B8(0x2F1);
                        break;
                    case 9:                         /* switch 3 */
                        fn_800C25B8(0x2E8);
                        M2C_FIELD(arg0, u32 *, 0x248) = 1U;
                        break;
                    }
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x23B) != 0) {
                M2C_FIELD(arg0, u8 *, 0x23B) = 0U;
                M2C_FIELD(arg0, u32 *, 0x250) = (u32) (M2C_FIELD(arg0, u32 *, 0x250) + 1);
                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x24C);
                switch (temp_r0_3) {                /* switch 4; irregular */
                case 1:                             /* switch 4 */
                    temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x250);
                    switch (temp_r0_4) {            /* switch 5 */
                    case 0:                         /* switch 5 */
                    case 1:                         /* switch 5 */
                    case 3:                         /* switch 5 */
                    case 4:                         /* switch 5 */
                    case 6:                         /* switch 5 */
                    case 7:                         /* switch 5 */
                    case 9:                         /* switch 5 */
                    case 10:                        /* switch 5 */
                        break;
                    case 2:                         /* switch 5 */
                        fn_800C25B8(0x300);
                        break;
                    case 5:                         /* switch 5 */
                        fn_800C25B8(0x2F2);
                        break;
                    case 8:                         /* switch 5 */
                        fn_800C25B8(0x2DE);
                        break;
                    case 11:                        /* switch 5 */
                        fn_800C25B8(0x304);
                        break;
                    }
                    break;
                case 2:                             /* switch 4 */
                    switch ((s32) M2C_FIELD(arg0, u32 *, 0x250)) {
                    case 2:
                        fn_800C25B8(0xA4);
                        break;
                    }
                    break;
                case 3:                             /* switch 4 */
                    temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x250);
                    switch ((s32) temp_r0_5) {      /* switch 6; irregular */
                    case 1:                         /* switch 6 */
                        fn_800C25B8(0xA3);
                        break;
                    case 4:                         /* switch 6 */
                        fn_800C25B8(0x2DD);
                        break;
                    case 7:                         /* switch 6 */
                        fn_800C25B8(0x2E7);
                        break;
                    }
                    break;
                default:                            /* switch 4 */
                    if (temp_r0_3 & 1) {
                        switch ((s32) M2C_FIELD(arg0, u32 *, 0x250)) {
                        case 1:
                            fn_800C25B8(0x2E7);
                            break;
                        }
                    } else {
                        temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x250);
                        switch ((s32) temp_r0_6) {  /* switch 7; irregular */
                        case 1:                     /* switch 7 */
                            fn_800C25B8(0x2DD);
                            break;
                        case 4:                     /* switch 7 */
                            fn_800C25B8(0x304);
                            break;
                        }
                    }
                    break;
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x23C) != 0) {
                M2C_FIELD(arg0, u8 *, 0x23C) = 0U;
                temp_r0_7 = 6 - M2C_FIELD(arg0, u8 *, 0x177);
                switch (temp_r0_7) {                /* switch 8; irregular */
                case 0:                             /* switch 8 */
                    fn_800C29C4();
                    fn_800C25B8(0x305);
                    M2C_FIELD(arg0, f32 *, 0x270) = (f32) lbl_17_rodata_12C;
                    return;
                case 1:                             /* switch 8 */
                    if (M2C_FIELD(arg0, f32 *, 0xC4) < lbl_17_rodata_130) {
                        fn_800C25B8(0xCF);
                        return;
                    }
                    fn_800C25B8(0x2F4);
                    return;
                case 3:                             /* switch 8 */
                    if (M2C_FIELD(arg0, f32 *, 0xC4) < lbl_17_rodata_134) {
                        fn_800C25B8(0xC4);
                        return;
                    }
                    fn_800C25B8(0x2F5);
                    return;
                case 5:                             /* switch 8 */
                    fn_800C25B8(0x2FB);
                    return;
                }
            }
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x270) = (f32) (M2C_FIELD(arg0, f32 *, 0x270) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x270) <= lbl_17_rodata_C0) {
                fn_800C25B8(0x2EB);
                fn_800C25B8(0x2E9);
                M2C_FIELD(arg0, u8 *, 0x238) = (u8) (M2C_FIELD(arg0, u8 *, 0x238) + 1);
                return;
            }
            break;
        case 3:                                     /* switch 1 */
            if ((u8) M2C_FIELD(arg0, u8 *, 0x23D) != 0) {
                M2C_FIELD(arg0, u8 *, 0x23D) = 0U;
                fn_800C25B8(0x302);
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x23E) != 0) {
                M2C_FIELD(arg0, u8 *, 0x23E) = 0U;
                M2C_FIELD(arg0, s32 *, 0x254) = (s32) (M2C_FIELD(arg0, s32 *, 0x254) + 1);
                temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x254) % 6u;
                switch (temp_r0_8) {                /* switch 9; irregular */
                case 0:                             /* switch 9 */
                    fn_800C25B8(0x2EA);
                    break;
                case 1:                             /* switch 9 */
                    fn_800C25B8(0x2EA);
                    break;
                case 2:                             /* switch 9 */
                    fn_800C25B8(0x2FF);
                    break;
                case 4:                             /* switch 9 */
                    fn_800C25B8(0x2EC);
                    break;
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x23F) != 0) {
                M2C_FIELD(arg0, u8 *, 0x23F) = 0U;
                M2C_FIELD(arg0, u32 *, 0x258) = (u32) (M2C_FIELD(arg0, u32 *, 0x258) + 1);
                if ((u32) M2C_FIELD(arg0, u32 *, 0x258) == 1U) {
                    fn_800C25B8(0x2ED);
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x240) != 0) {
                M2C_FIELD(arg0, u8 *, 0x240) = 0U;
                M2C_FIELD(arg0, u32 *, 0x25C) = (u32) (M2C_FIELD(arg0, u32 *, 0x25C) + 1);
                temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x25C);
                if (temp_r0_9 == 1) {
                    fn_800C25B8(0x2EE);
                } else if (!(temp_r0_9 & 1)) {
                    fn_800C25B8(0x2F9);
                } else {
                    fn_800C25B8(0x2EF);
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x241) != 0) {
                M2C_FIELD(arg0, u8 *, 0x241) = 0U;
                M2C_FIELD(arg0, s32 *, 0x260) = (s32) (M2C_FIELD(arg0, s32 *, 0x260) + 1);
                if ((u32) (M2C_FIELD(arg0, s32 *, 0x260) & 1) == 1) {
                    fn_800C25B8(0x2FD);
                } else {
                    fn_800C25B8(0x2FC);
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x242) != 0) {
                M2C_FIELD(arg0, u8 *, 0x242) = 0U;
                M2C_FIELD(arg0, u32 *, 0x264) = (u32) (M2C_FIELD(arg0, u32 *, 0x264) + 1);
                if ((u32) M2C_FIELD(arg0, u32 *, 0x264) == 1U) {
                    fn_800C25B8(0x2F0);
                }
            }
            temp_r4_2 = M2C_FIELD(arg0, u32 *, 0x26C);
            if ((temp_r4_2 == 0U) && ((s32) (M2C_FIELD(arg0, s32 *, 0x208) - M2C_FIELD(arg0, s32 *, 0x200)) >= 0x708)) {
                M2C_FIELD(arg0, u32 *, 0x26C) = (u32) (temp_r4_2 + 1);
                fn_800C25B8(0x2F6);
            }
            break;
        }
        break;
        }
    }
}
