#include "types.h"

extern f32 lbl_15_rodata_C0;
extern s32 lbl_15_rodata_B4;
extern f32 lbl_15_rodata_E8;
extern f32 lbl_15_rodata_EC;
extern f32 lbl_15_rodata_F0;
extern f32 lbl_15_rodata_F4;
extern f32 lbl_15_rodata_F8;
extern f32 lbl_15_rodata_FC;
extern f32 lbl_15_rodata_100;
extern f32 lbl_15_rodata_104;
extern f32 lbl_15_rodata_108;
extern f32 lbl_15_rodata_10C;
extern f32 lbl_15_rodata_110;
extern f32 lbl_15_rodata_114;
extern f32 lbl_15_rodata_118;
extern f32 lbl_15_rodata_11C;
extern f32 lbl_15_rodata_120;
extern f32 lbl_15_rodata_124;
extern f32 lbl_15_rodata_128;
extern f32 lbl_15_rodata_12C;
extern f32 lbl_15_rodata_130;
extern f32 lbl_15_rodata_134;
extern f32 lbl_15_rodata_138;
extern f32 lbl_15_rodata_13C;
extern f32 lbl_15_rodata_140;
extern f32 lbl_15_rodata_144;
extern s32 lbl_15_data_20;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern s32 lbl_80386170;

f32 fn_8015ECE4(void *);
u32 fn_8015E904(void *, void *);
void fn_8015E8DC(void *, void *, f32);
f32 fn_8003C370(f32, f32, f32, f32, f32);
f32 fn_8003C180(f32, f32, f32, u32);
s32 fn_800B4B2C(void);
void fn_15_1ECC(void *, s32);
u32 fn_800547E8(u32, u32, u32, f32);
void fn_800547D4(s32, s32, f32);
void fn_80091E9C(s32, s32, s32, f32, f32, s32);
void fn_800D335C(void *, void *, s32, s32, void *, s32, s32, s32, f32);
void fn_800D2718(void *, f32);
void fn_800D22B4(void *, f32, f32);
void fn_800D235C(void *, f32);

void fn_15_AE8(void * __restrict arg0) {
    void *self = arg0;
    u8 frame[0x80];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    f32 var_f1;
    f32 var_f2;
    f32 var_f3;
    s16 temp_r0_2;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_7;
    u8 temp_r0;
    s32 var_r30;

    if ((u8) M2C_FIELD(self, u8 *, 0x130) != (u8) M2C_FIELD(self, u8 *, 0x12F)) {
        M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0x104) + lbl_15_rodata_E8);
        M2C_FIELD(self, u8 *, 0x130) = (u8) M2C_FIELD(self, u8 *, 0x12F);
        M2C_FIELD(self, s32 *, 0xC4) = 0x8002;
        if ((u8) M2C_FIELD(self, u8 *, 0x130) == 0xFF) {
            M2C_FIELD(self, s16 *, 0xF6) = 2;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0);
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            M2C_FIELD(self, u8 *, 0x12D) = 0U;
            M2C_FIELD(self, s8 *, 0x138) = 1;
            M2C_FIELD(self, u8 *, 0x124) = 0xAU;
        }
    }
    if ((u8) M2C_FIELD(self, u8 *, 0x125) == 0) {
        temp_r0 = M2C_FIELD(self, u8 *, 0x124);
        switch (temp_r0) {                          /* switch 1 */
        case 0:                                     /* switch 1 */
            M2C_FIELD(self, s8 *, 0x144) = 1;
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_EC;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 1:                                     /* switch 1 */
            if (fn_800B4B2C() == 0) {
                M2C_FIELD(self, s8 *, 0x145) = 1;
                M2C_FIELD(self, s16 *, 0xF6) = 0;
                M2C_FIELD(self, s16 *, 0xF8) = 0;
                M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F0;
                M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
                M2C_FIELD(self, u8 *, 0x125) = 1U;
            }
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(self, s8 *, 0x138) = 1;
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_EC;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 3:                                     /* switch 1 */
        case 5:                                     /* switch 1 */
            M2C_FIELD(self, s8 *, 0x146) = 1;
            M2C_FIELD(self, s16 *, 0xF6) = 3;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F4;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 4:                                     /* switch 1 */
        case 6:                                     /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F8;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 7:                                     /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 4;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0);
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 8:                                     /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F8;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            M2C_FIELD(self, u8 *, 0x124) = 3U;
            break;
        case 10:                                    /* switch 1 */
        case 12:                                    /* switch 1 */
        case 14:                                    /* switch 1 */
        case 16:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 1;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_EC;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 11:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 5;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0);
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 13:                                    /* switch 1 */
        case 15:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 6;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0);
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 17:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 4;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0);
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            M2C_FIELD(self, u8 *, 0x124) = 0xAU;
            break;
        }
    }
    temp_r0_2 = M2C_FIELD(self, s16 *, 0xF6);
    if ((u32) temp_r0_2 <= 6U) {
        switch (temp_r0_2) {                        /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            M2C_FIELD(self, u8 *, 0x12D) = (u8) (M2C_FIELD(self, s32 *, 0xC4) == 0);
            if (M2C_FIELD(self, s16 *, 0xF8) == 0) {
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) != 0) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8000;
                }
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
            }
            if (M2C_FIELD(self, f32 *, 0xFC) >= M2C_FIELD(self, f32 *, 0x104)) {
                M2C_FIELD(self, u8 *, 0x125) = 0U;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1 = temp_f4 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2 = temp_f3 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 112) = lbl_15_rodata_C0;
            M2C_FIELD(frame, f32 *, 108) = temp_f1;
            M2C_FIELD(frame, f32 *, 104) = temp_f2;
            temp_f1_2 = fn_8015ECE4((void *)(frame + 104));
            temp_f1_2 = fn_8003C370(lbl_15_rodata_FC, lbl_15_rodata_100, lbl_15_rodata_104, lbl_15_rodata_108, temp_f1_2);
            if (temp_f1_2 > lbl_15_rodata_C0) {
                var_f25 = lbl_15_rodata_10C * lbl_80385B00;
                var_f25 = temp_f1_2 > var_f25 ? var_f25 : temp_f1_2;
                fn_8015E904((void *)(frame + 104), (void *)(frame + 104));
                fn_8015E8DC((void *)(frame + 104), (void *)(frame + 104), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 104));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 108));
                break;
            }
            break;
        case 1:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            if (M2C_FIELD(self, s16 *, 0xF8) == 0) {
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) != 1) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8001;
                }
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
            }
            if (M2C_FIELD(self, f32 *, 0xFC) >= M2C_FIELD(self, f32 *, 0x104)) {
                M2C_FIELD(self, u8 *, 0x125) = 0U;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4_2 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3_2 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1_3 = temp_f4_2 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_2 = temp_f3_2 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 100) = lbl_15_rodata_C0;
            M2C_FIELD(frame, f32 *, 96) = temp_f1_3;
            M2C_FIELD(frame, f32 *, 92) = temp_f2_2;
            temp_f1_4 = fn_8015ECE4((void *)(frame + 92));
            temp_f1_4 = fn_8003C370(lbl_15_rodata_FC, lbl_15_rodata_100, lbl_15_rodata_104, lbl_15_rodata_108, temp_f1_4);
            if (temp_f1_4 > lbl_15_rodata_C0) {
                var_f25 = lbl_15_rodata_10C * lbl_80385B00;
                var_f25 = temp_f1_4 > var_f25 ? var_f25 : temp_f1_4;
                fn_8015E904((void *)(frame + 92), (void *)(frame + 92));
                fn_8015E8DC((void *)(frame + 92), (void *)(frame + 92), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 92));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 96));
                break;
            }
            break;
        case 2:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 0;
            if (M2C_FIELD(self, s16 *, 0xF8) == 0) {
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 0) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8009;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
            } else if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 1) {
                M2C_FIELD(self, u8 *, 0x125) = 0U;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f1_5 = lbl_15_rodata_C0 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 88) = lbl_15_rodata_C0;
            M2C_FIELD(frame, f32 *, 84) = lbl_15_rodata_C0 - M2C_FIELD(self, f32 *, 0x11C);
            M2C_FIELD(frame, f32 *, 80) = temp_f1_5;
            temp_f1_6 = fn_8015ECE4((void *)(frame + 80));
            temp_f1_6 = fn_8003C370(lbl_15_rodata_C0, lbl_15_rodata_100, lbl_15_rodata_108, lbl_15_rodata_108, temp_f1_6);
            if (temp_f1_6 > lbl_15_rodata_C0) {
                var_f25 = lbl_15_rodata_110 * lbl_80385B00;
                var_f25 = temp_f1_6 > var_f25 ? var_f25 : temp_f1_6;
                fn_8015E904((void *)(frame + 80), (void *)(frame + 80));
                fn_8015E8DC((void *)(frame + 80), (void *)(frame + 80), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 80));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 84));
                break;
            }
            break;
        case 3:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            M2C_FIELD(self, u8 *, 0x12D) = (u8) (M2C_FIELD(self, s32 *, 0xC4) == 0);
            temp_r3 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r3) {                      /* switch 3 */
            case 0:                                 /* switch 3 */
                M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(self, s32 *, 0x108) = 0;
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                /* fallthrough */
            case 1:                                 /* switch 3 */
                M2C_FIELD(self, f32 *, 0x100) = (f32) (M2C_FIELD(self, f32 *, 0x100) - lbl_80385B08);
                if (M2C_FIELD(self, f32 *, 0x100) <= lbl_15_rodata_C0) {
                    M2C_FIELD(self, u8 *, 0x126) = (u8) (M2C_FIELD(self, u8 *, 0x126) | (0x11 << M2C_FIELD(self, s32 *, 0x108)));
                    M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
                    if ((s32) M2C_FIELD(self, s32 *, 0x108) < 4) {
                        M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_114;
                    } else {
                        M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_EC;
                        M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                    }
                }
                break;
            case 2:                                 /* switch 3 */
                if (M2C_FIELD(self, f32 *, 0xFC) >= M2C_FIELD(self, f32 *, 0x104)) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4_3 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3_3 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1_7 = temp_f4_3 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_3 = temp_f3_3 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 76) = lbl_15_rodata_C0;
            M2C_FIELD(frame, f32 *, 72) = temp_f1_7;
            M2C_FIELD(frame, f32 *, 68) = temp_f2_3;
            temp_f1_8 = fn_8015ECE4((void *)(frame + 68));
            temp_f1_8 = fn_8003C370(lbl_15_rodata_FC, lbl_15_rodata_100, lbl_15_rodata_104, lbl_15_rodata_108, temp_f1_8);
            if (temp_f1_8 > lbl_15_rodata_C0) {
                var_f25 = lbl_15_rodata_10C * lbl_80385B00;
                var_f25 = temp_f1_8 > var_f25 ? var_f25 : temp_f1_8;
                fn_8015E904((void *)(frame + 68), (void *)(frame + 68));
                fn_8015E8DC((void *)(frame + 68), (void *)(frame + 68), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 68));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 72));
                break;
            }
            break;
        case 4:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 0;
            M2C_FIELD(self, u8 *, 0x12D) = 0U;
            temp_r3_2 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r3_2) {                    /* switch 4 */
            case 0:                                 /* switch 4 */
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                break;
            case 3:                                 /* switch 4 */
                temp_r0_4 = M2C_FIELD(self, s32 *, 0xC4);
                if ((temp_r0_4 == 0) || (temp_r0_4 == 1)) {
                    M2C_FIELD(self, u8 *, 0x127) = 1U;
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8003;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 4:                                 /* switch 4 */
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 4) {
                    if ((u8) M2C_FIELD(self, u8 *, 0x131) >= 8U) {
                        M2C_FIELD(self, s8 *, 0x12C) = 1;
                    }
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 5:                                 /* switch 4 */
                if ((u8) M2C_FIELD(self, u8 *, 0x127) == 0) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8005;
                    M2C_FIELD(self, s8 *, 0x12C) = 0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 6:                                 /* switch 4 */
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 0) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_r3_3 = M2C_FIELD(self, s16 *, 0xF8);
            temp_r0_5 = 2 & ((s32) ~((temp_r3_3 - 2) | (2 - temp_r3_3)) >> 0x1F);
            switch (temp_r0_5) {                    /* switch 5 */
            case 0:                                 /* switch 5 */
                var_f27 = lbl_15_rodata_C0;
                var_f29 = lbl_15_rodata_108;
                var_f30 = var_f29;
                var_f31 = lbl_15_rodata_118;
                var_f26 = var_f27;
                var_f25 = var_f27;
                var_f28 = var_f27;
                break;
            case 1:                                 /* switch 5 */
                var_f25 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f27 = lbl_15_rodata_C0;
                var_f28 = lbl_15_rodata_FC;
                var_f29 = lbl_15_rodata_104;
                var_f30 = lbl_15_rodata_108;
                var_f31 = lbl_15_rodata_100;
                break;
            case 2:                                 /* switch 5 */
                var_f29 = lbl_15_rodata_11C;
                var_f30 = var_f29;
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f25 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f27 = lbl_15_rodata_C0;
                var_f28 = lbl_15_rodata_FC;
                var_f31 = lbl_15_rodata_118;
                break;
            case 3:                                 /* switch 5 */
                var_f29 = lbl_15_rodata_11C;
                var_f30 = var_f29;
                var_f25 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f27 = lbl_15_rodata_C0;
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f28 = var_f27;
                var_f31 = lbl_15_rodata_120;
                break;
            }
            temp_f1_9 = var_f26 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_4 = var_f25 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 60) = temp_f1_9;
            M2C_FIELD(frame, f32 *, 56) = temp_f2_4;
            M2C_FIELD(frame, f32 *, 64) = var_f27 - lbl_15_rodata_C0;
            temp_f1_10 = fn_8015ECE4((void *)(frame + 56));
            temp_f1_10 = fn_8003C370(var_f28, lbl_15_rodata_100, var_f29, var_f30, temp_f1_10);
            var_f25 = temp_f1_10;
            if (var_f25 > lbl_15_rodata_C0) {
                if (var_f31 >= lbl_15_rodata_C0) {
                    var_f1 = lbl_15_rodata_124 * var_f31 * lbl_80385B00;
                    var_f31 = var_f1;
                    if (var_f25 > var_f31) {
                        var_f25 = var_f31;
                    }
                }
                fn_8015E904((void *)(frame + 56), (void *)(frame + 56));
                fn_8015E8DC((void *)(frame + 56), (void *)(frame + 56), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 56));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 60));
                break;
            }
            break;
        case 5:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 0;
            temp_r0_4 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r0_4) {                    /* switch 6 */
            case 0:                                 /* switch 6 */
                M2C_FIELD(self, s32 *, 0xC4) = 0x8006;
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                break;
            case 1:                                 /* switch 6 */
                if (M2C_FIELD(self, f32 *, 0xFC) >= lbl_15_rodata_F0) {
                    M2C_FIELD(self, s8 *, 0x149) = 1;
                    M2C_FIELD(self, s8 *, 0x128) = 1;
                    M2C_FIELD(frame, s32 *, 116) = M2C_FIELD(&lbl_15_rodata_B4, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 120) = M2C_FIELD(&lbl_15_rodata_B4, s32 *, 4);
                    M2C_FIELD(frame, s32 *, 124) = M2C_FIELD(&lbl_15_rodata_B4, s32 *, 8);
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                    fn_800D335C((void *)(frame + 24), &lbl_80386170, 0, 0xCC, (void *)(frame + 116), 0, 0, 1, lbl_15_rodata_EC);
                    M2C_FIELD(frame, s32 *, 16) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 20) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2718((void *)(frame + 16), lbl_15_rodata_128);
                    M2C_FIELD(frame, s32 *, 8) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 12) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D22B4((void *)(frame + 8), lbl_15_rodata_C0, lbl_15_rodata_12C);
                    M2C_FIELD(frame, s32 *, 0) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 4) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D235C((void *)(frame + 0), lbl_15_rodata_130);
                }
                break;
            case 2:                                 /* switch 6 */
                if (M2C_FIELD(self, f32 *, 0xFC) >= lbl_15_rodata_134) {
                    M2C_FIELD(self, s8 *, 0x128) = 2;
                }
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 7) {
                    var_r30 = 0;
                    do {
                        fn_15_1ECC(self, var_r30);
                        var_r30 += 1;
                    } while (var_r30 < 0x1E);
                    if ((u8) M2C_FIELD(self, u8 *, 0xF5) != 0) {
                        fn_800547E8(M2C_FIELD(self, u32 *, 0xC8), (u32) &lbl_15_data_20, 1U, lbl_15_rodata_F0);
                    }
                    M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_C0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                    fn_80091E9C(0x58, 0, 0, lbl_15_rodata_EC, lbl_15_rodata_C0, 0);
                }
                break;
            case 3:                                 /* switch 6 */
                var_f3 = lbl_15_rodata_EC;
                M2C_FIELD(self, f32 *, 0x100) = ((lbl_80385B08 * lbl_15_rodata_130) + M2C_FIELD(self, f32 *, 0x100));
                temp_f0 = M2C_FIELD(self, f32 *, 0x100);
                var_f3 = temp_f0 > var_f3 ? var_f3 : temp_f0;
                M2C_FIELD(self, f32 *, 0x100) = var_f3;
                M2C_FIELD(self, f32 *, 0x110) = fn_8003C180(lbl_15_rodata_C0, lbl_15_rodata_138, M2C_FIELD(self, f32 *, 0x100), 1U);
                if (M2C_FIELD(self, f32 *, 0x100) >= lbl_15_rodata_EC) {
                    M2C_FIELD(self, s8 *, 0x14A) = 1;
                    M2C_FIELD(self, s8 *, 0x12C) = 1;
                    M2C_FIELD(self, s8 *, 0x12E) = 0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 4:                                 /* switch 6 */
                if (M2C_FIELD(self, f32 *, 0xFC) >= lbl_15_rodata_13C) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8008;
                    if ((u8) M2C_FIELD(self, u8 *, 0xF5) != 0) {
                        fn_800547D4(M2C_FIELD(self, s32 *, 0xC8), 1, lbl_15_rodata_F8);
                    }
                    M2C_FIELD(self, s8 *, 0x12C) = 0;
                    M2C_FIELD(self, s8 *, 0x12E) = 0;
                    M2C_FIELD(self, s8 *, 0x14B) = 1;
                    M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_C0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 5:                                 /* switch 6 */
                var_f2 = lbl_15_rodata_EC;
                M2C_FIELD(self, f32 *, 0x100) = (f32) (M2C_FIELD(self, f32 *, 0x100) + lbl_80385B08);
                temp_f0_2 = M2C_FIELD(self, f32 *, 0x100);
                var_f2 = temp_f0_2 > var_f2 ? var_f2 : temp_f0_2;
                M2C_FIELD(self, f32 *, 0x100) = var_f2;
                M2C_FIELD(self, f32 *, 0x110) = fn_8003C180(lbl_15_rodata_138, lbl_15_rodata_C0, M2C_FIELD(self, f32 *, 0x100), 1U);
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 1) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_r3_3 = M2C_FIELD(self, s16 *, 0xF8);
            temp_r0_7 = 3 & ((s32) ~((temp_r3_3 - 5) | (5 - temp_r3_3)) >> 0x1F);
            switch (temp_r0_7) {                    /* switch 7 */
            case 0:                                 /* switch 7 */
                var_f30 = lbl_15_rodata_108;
                var_f25 = lbl_15_rodata_C0;
                var_f29 = var_f30;
                var_f28 = lbl_15_rodata_118;
                var_f26 = var_f25;
                var_f27 = var_f25;
                var_f31 = var_f25;
                break;
            case 1:                                 /* switch 7 */
                var_f27 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f25 = lbl_15_rodata_C0;
                var_f31 = lbl_15_rodata_FC;
                var_f30 = lbl_15_rodata_104;
                var_f29 = lbl_15_rodata_108;
                var_f28 = lbl_15_rodata_100;
                break;
            case 2:                                 /* switch 7 */
                var_f30 = lbl_15_rodata_11C;
                var_f29 = var_f30;
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f27 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f25 = lbl_15_rodata_C0;
                var_f31 = lbl_15_rodata_FC;
                var_f28 = lbl_15_rodata_118;
                break;
            case 3:                                 /* switch 7 */
                var_f30 = lbl_15_rodata_11C;
                var_f29 = var_f30;
                var_f27 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f25 = lbl_15_rodata_C0;
                var_f31 = var_f25;
                var_f28 = lbl_15_rodata_120;
                break;
            }
            temp_f1_11 = var_f26 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_5 = var_f27 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 48) = temp_f1_11;
            M2C_FIELD(frame, f32 *, 44) = temp_f2_5;
            M2C_FIELD(frame, f32 *, 52) = var_f25 - lbl_15_rodata_C0;
            temp_f1_12 = fn_8015ECE4((void *)(frame + 44));
            temp_f1_12 = fn_8003C370(var_f31, lbl_15_rodata_100, var_f30, var_f29, temp_f1_12);
            var_f25 = temp_f1_12;
            if (var_f25 > lbl_15_rodata_C0) {
                if (var_f28 >= lbl_15_rodata_C0) {
                    var_f1 = lbl_15_rodata_124 * var_f28 * lbl_80385B00;
                    var_f28 = var_f1;
                    if (var_f25 > var_f28) {
                        var_f25 = var_f28;
                    }
                }
                fn_8015E904((void *)(frame + 44), (void *)(frame + 44));
                fn_8015E8DC((void *)(frame + 44), (void *)(frame + 44), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 44));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 48));
                break;
            }
            break;
        case 6:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            temp_r0_4 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r0_4) {                    /* switch 8 */
            case 0:                                 /* switch 8 */
                M2C_FIELD(self, s8 *, 0x14C) = 1;
                M2C_FIELD(self, s8 *, 0x12C) = 1;
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                break;
            case 1:                                 /* switch 8 */
                if (M2C_FIELD(self, f32 *, 0xFC) > lbl_15_rodata_130) {
                    M2C_FIELD(self, s8 *, 0x129) = 1;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 2:                                 /* switch 8 */
                if (M2C_FIELD(self, f32 *, 0xFC) > lbl_15_rodata_140) {
                    M2C_FIELD(self, s8 *, 0x12C) = 0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 3:                                 /* switch 8 */
                if (M2C_FIELD(self, f32 *, 0xFC) > lbl_15_rodata_144) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4_4 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3_4 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1_13 = temp_f4_4 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_6 = temp_f3_4 - M2C_FIELD(self, f32 *, 0x118);
            M2C_FIELD(frame, f32 *, 40) = lbl_15_rodata_C0;
            M2C_FIELD(frame, f32 *, 36) = temp_f1_13;
            M2C_FIELD(frame, f32 *, 32) = temp_f2_6;
            temp_f1_14 = fn_8015ECE4((void *)(frame + 32));
            temp_f1_14 = fn_8003C370(lbl_15_rodata_FC, lbl_15_rodata_100, lbl_15_rodata_104, lbl_15_rodata_108, temp_f1_14);
            if (temp_f1_14 > lbl_15_rodata_C0) {
                var_f25 = lbl_15_rodata_10C * lbl_80385B00;
                var_f25 = temp_f1_14 > var_f25 ? var_f25 : temp_f1_14;
                fn_8015E904((void *)(frame + 32), (void *)(frame + 32));
                fn_8015E8DC((void *)(frame + 32), (void *)(frame + 32), var_f25);
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + M2C_FIELD(frame, f32 *, 32));
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + M2C_FIELD(frame, f32 *, 36));
            }
            break;
        }
    }
}
