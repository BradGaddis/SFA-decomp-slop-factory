#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK lbl_80385C90;
extern u8 *lbl_80386420;
extern void *lbl_80386424;
extern s32 lbl_80386428;

void fn_80115344(u32 arg0) {
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r5;
    void *temp_r6;

    if ((arg0 != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 2) && ((void *) lbl_80386420 != NULL)) {
        M2C_FIELD(lbl_80386420, u8 *, 0x4C) = (u8) (M2C_FIELD(lbl_80386420, u8 *, 0x4C) + 1);
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x102);
        if (temp_r0 != 0) {
            temp_r6 = lbl_80386420 + ((temp_r0 * 2) & 0x1FE);
            temp_r5 = M2C_FIELD(temp_r6, u8 *, 0x60);
            if ((s8) temp_r5 >= 0) {
                M2C_FIELD(temp_r6, u8 *, 0x60) = (u8) (temp_r5 + 1);
                if ((s8) M2C_FIELD(temp_r6, u8 *, 0x60) == (s8) M2C_FIELD(temp_r6, u8 *, 0x61)) {
                    M2C_FIELD(temp_r6, u8 *, 0x60) = -2U;
                    temp_r0_2 = M2C_FIELD(lbl_80386420, u8 *, 0x4D);
                    if ((s8) temp_r0_2 < 4) {
                        if ((u8) M2C_FIELD(arg0, u8 *, 4) == 4) {
                            M2C_FIELD((lbl_80386420 + ((s8) temp_r0_2 * 0xC)), f32 *, 0x260) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                            M2C_FIELD((lbl_80386420 + ((s8) M2C_FIELD(lbl_80386420, u8 *, 0x4D) * 0xC)), f32 *, 0x264) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                            M2C_FIELD((lbl_80386420 + ((s8) M2C_FIELD(lbl_80386420, u8 *, 0x4D) * 0xC)), f32 *, 0x268) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                        }
                        M2C_FIELD(lbl_80386420, u8 *, 0x4D) = (u8) (M2C_FIELD(lbl_80386420, u8 *, 0x4D) + 1);
                    }
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0xFE) = 1U;
    }
}

void fn_8011542C(void) {
    s16 temp_r8_2;
    s32 var_ctr;
    s32 var_r4;
    s32 var_r7_2;
    u16 temp_r0_2;
    u16 temp_r8;
    u32 temp_r0;
    void *temp_r8_3;
    u8 *var_r6;
    u8 *var_r7;

    var_r6 = lbl_80386424;
    if ((void *) lbl_80386420 != NULL) {
        M2C_FIELD(lbl_80386420, s16 *, 0x3E) = 0;
        var_r7 = lbl_80386420;
        M2C_FIELD(lbl_80386420, s16 *, 0x40) = 0;
        M2C_FIELD(lbl_80386420, s16 *, 0x42) = 0;
        M2C_FIELD(lbl_80386420, s16 *, 0x44) = 0;
        M2C_FIELD(lbl_80386420, s16 *, 0x46) = 0;
        M2C_FIELD(lbl_80386420, s16 *, 0x48) = 0;
        var_ctr = 0x10;
        do {
            var_r4 = 0;
            M2C_FIELD(var_r7, s8 *, 0x60) = -1;
            M2C_FIELD(var_r7, s8 *, 0x61) = 0;
            M2C_FIELD(var_r7, s8 *, 0x62) = -1;
            M2C_FIELD(var_r7, s8 *, 0x63) = 0;
            M2C_FIELD(var_r7, s8 *, 0x64) = -1;
            M2C_FIELD(var_r7, s8 *, 0x65) = 0;
            M2C_FIELD(var_r7, s8 *, 0x66) = -1;
            M2C_FIELD(var_r7, s8 *, 0x67) = 0;
            M2C_FIELD(var_r7, s8 *, 0x68) = -1;
            M2C_FIELD(var_r7, s8 *, 0x69) = 0;
            M2C_FIELD(var_r7, s8 *, 0x6A) = -1;
            M2C_FIELD(var_r7, s8 *, 0x6B) = 0;
            M2C_FIELD(var_r7, s8 *, 0x6C) = -1;
            M2C_FIELD(var_r7, s8 *, 0x6D) = 0;
            M2C_FIELD(var_r7, s8 *, 0x6E) = -1;
            M2C_FIELD(var_r7, s8 *, 0x6F) = 0;
            M2C_FIELD(var_r7, s8 *, 0x70) = -1;
            M2C_FIELD(var_r7, s8 *, 0x71) = 0;
            M2C_FIELD(var_r7, s8 *, 0x72) = -1;
            M2C_FIELD(var_r7, s8 *, 0x73) = 0;
            M2C_FIELD(var_r7, s8 *, 0x74) = -1;
            M2C_FIELD(var_r7, s8 *, 0x75) = 0;
            M2C_FIELD(var_r7, s8 *, 0x76) = -1;
            M2C_FIELD(var_r7, s8 *, 0x77) = 0;
            M2C_FIELD(var_r7, s8 *, 0x78) = -1;
            M2C_FIELD(var_r7, s8 *, 0x79) = 0;
            M2C_FIELD(var_r7, s8 *, 0x7A) = -1;
            M2C_FIELD(var_r7, s8 *, 0x7B) = 0;
            M2C_FIELD(var_r7, s8 *, 0x7C) = -1;
            M2C_FIELD(var_r7, s8 *, 0x7D) = 0;
            M2C_FIELD(var_r7, s8 *, 0x7E) = -1;
            M2C_FIELD(var_r7, s8 *, 0x7F) = 0;
            var_r7 += 0x20;
            var_ctr -= 1;
        } while (var_ctr != 0);
loop_22:
        if (var_r4 < (s32) lbl_80386428) {
            temp_r8 = M2C_FIELD(var_r6, u16 *, 0);
            if ((temp_r8 & 0x8000) && !(temp_r8 & ~0xFFFFDFFF)) {
                temp_r0 = temp_r8 & 0xF;
                switch (temp_r0) {
                case 0:
                    M2C_FIELD(lbl_80386420, s16 *, 0x40) = (s16) (M2C_FIELD(lbl_80386420, s16 *, 0x40) + 1);
                    temp_r8_2 = M2C_FIELD(var_r6, s16 *, 0xC);
                    if (temp_r8_2 > 0) {
                        temp_r8_3 = lbl_80386420 + ((temp_r8_2 * 2) & 0x1FE);
                        M2C_FIELD(temp_r8_3, u8 *, 0x61) = (u8) (M2C_FIELD(temp_r8_3, u8 *, 0x61) + 1);
                        if ((s8) M2C_FIELD(temp_r8_3, u8 *, 0x61) > 1) {
                            var_r7_2 = 0;
                        } else {
                            var_r7_2 = 1;
                            M2C_FIELD(temp_r8_3, s8 *, 0x60) = 0;
                        }
                        M2C_FIELD(lbl_80386420, s16 *, 0x3E) = (s16) (M2C_FIELD(lbl_80386420, s16 *, 0x3E) + var_r7_2);
                    }
                    break;
                case 1:
                    if (((u8) M2C_FIELD(&lbl_80385C90, u8 *, 1) == 2) && ((temp_r0_2 = M2C_FIELD(var_r6, u16 *, 2), ((temp_r0_2 == 0x33) != 0)) || (temp_r0_2 == 0x31))) {
                        M2C_FIELD(var_r6, u16 *, 0) = (u16) (M2C_FIELD(var_r6, u16 *, 0) & 0x7FFF);
                    }
                    M2C_FIELD(lbl_80386420, s16 *, 0x42) = (s16) (M2C_FIELD(lbl_80386420, s16 *, 0x42) + 1);
                    break;
                case 4:
                    M2C_FIELD(var_r6, u16 *, 0) = (u16) (temp_r8 & 0xFFFFEFFF);
                    M2C_FIELD(lbl_80386420, s16 *, 0x44) = (s16) (M2C_FIELD(lbl_80386420, s16 *, 0x44) + 1);
                    break;
                case 8:
                    M2C_FIELD(lbl_80386420, s16 *, 0x46) = (s16) (M2C_FIELD(lbl_80386420, s16 *, 0x46) + 1);
                    break;
                case 2:
                    M2C_FIELD(lbl_80386420, s16 *, 0x48) = (s16) (M2C_FIELD(lbl_80386420, s16 *, 0x48) + 1);
                    break;
                }
            }
            var_r4 += 1;
            var_r6 += 0x40;
            goto loop_22;
        }
        M2C_FIELD(lbl_80386420, s8 *, 0x2BC) = 0;
        M2C_FIELD(lbl_80386420, s8 *, 0x2BD) = 0;
        M2C_FIELD(lbl_80386420, s8 *, 0x2BE) = 0;
        M2C_FIELD(lbl_80386420, s8 *, 0x2BF) = 0;
    }
}
