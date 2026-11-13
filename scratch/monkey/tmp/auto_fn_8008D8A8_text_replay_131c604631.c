#include "types.h"
extern u32 fn_8008B610();

__declspec(section ".data") extern M2C_UNK lbl_8020B3B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80385DD0;
extern s16 lbl_80385EEA;
extern u32 lbl_80385EEC;
extern const f32 lbl_8038850C;
extern const f32 lbl_8038853C;
extern const f32 lbl_80388540;

extern M2C_UNK fn_8008B524;
extern M2C_UNK fn_8008B4C0;
extern M2C_UNK fn_8008B498;
u32 fn_8008D8A8(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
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
    f32 temp_f28;
    f32 temp_f30;
    s16 temp_r26;
    s32 temp_cr0_eq;
extern u8 var_r3[];
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r3;
extern u8 temp_r3_2[];
    u8 *var_r4;
    u8 temp_r5;
    u8 *var_r27;

    if ((u32) lbl_80385EEC != 0) {
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385EEC);
    }
    lbl_80385EEC = 0;
    fn_80073CD4(arg1);
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        lbl_80385EEC = (unsigned int) ((void (*)(...)) (temp_r3));
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0xC4;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B3B0;
        M2C_FIELD(temp_r3, void (**)(), 0x20) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_8008B610))))))))))))))))))))))))))))))))))))));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x24) = (unsigned int (*)(unsigned int)) (fn_8008B524);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, void (**)(), 0x2C) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_8008B4C0)))))))))))))));
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_8008B498)))))))))))))));
        M2C_FIELD(temp_r3, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x3C) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_8038850C;
        if ((void *) lbl_80385DD0 != NULL) {
            temp_f28 = lbl_8038853C;
            lbl_80385EEA = M2C_FIELD(M2C_FIELD(lbl_80385DD0, void **, 0x1C), s16 *, 0x10);
            temp_f30 = lbl_80388540;
            var_r27 = M2C_FIELD(lbl_80385DD0, void **, 0x18);
loop_25:
            if ((s16) M2C_FIELD(var_r27, s16 *, 0) >= 0) {
                temp_r0 = M2C_FIELD(var_r27, u32 *, 8);
                sp24 = temp_f28 * (f32) (u8) temp_r0;
                sp28 = temp_f28 * (f32) (u8) (temp_r0 >> 8U);
                sp2C = temp_f28 * (f32) (u8) (temp_r0 >> 0x10U);
                temp_r0_2 = M2C_FIELD(var_r27, u32 *, 0xC);
                sp30 = temp_f28 * (f32) (u8) temp_r0_2;
                sp34 = temp_f28 * (f32) (u8) (temp_r0_2 >> 8U);
                sp38 = temp_f28 * (f32) (u8) (temp_r0_2 >> 0x10U);
                temp_r0_3 = M2C_FIELD(var_r27, u32 *, 0x10);
                sp18 = temp_f28 * (f32) (u8) temp_r0_3;
                sp1C = temp_f28 * (f32) (u8) (temp_r0_3 >> 8U);
                sp20 = temp_f28 * (f32) (u8) (temp_r0_3 >> 0x10U);
                sp8 = temp_f30 * (f32) M2C_FIELD(var_r27, u8 *, 0x48);
                spC = temp_f30 * (f32) M2C_FIELD(var_r27, u8 *, 0x49);
                sp10 = temp_f30 * (f32) M2C_FIELD(var_r27, u8 *, 0x4A);
                sp14 = temp_f30 * (f32) M2C_FIELD(var_r27, u8 *, 0x4B);
                temp_r3_2 = (u8 *) fn_8008D558(0U, (u32) M2C_FIELD(var_r27, s16 *, 0), (u32) (var_r27 + 0x14), (u32) (var_r27 + 0x20), (u32) &sp24, (u32) &sp18, (u32) M2C_FIELD(var_r27, s16 *, 0x46), (u32) M2C_FIELD(var_r27, s16 *, 0x50), (f32) M2C_FIELD(var_r27, s16 *, 2), (f32) M2C_FIELD(var_r27, s16 *, 4));
                if (temp_r3_2 != 0) {
                    M2C_FIELD(temp_r3_2, f32 *, 0xD4) = sp8;
                    M2C_FIELD(temp_r3_2, f32 *, 0xD8) = spC;
                    M2C_FIELD(temp_r3_2, f32 *, 0xDC) = sp10;
                    M2C_FIELD(temp_r3_2, f32 *, 0xE0) = sp14;
                }
                temp_cr0_eq = temp_r3_2 == 0;
                if (temp_cr0_eq == 0) {
                    temp_r26 = M2C_FIELD(var_r27, s16 *, 0x26);
                    if (temp_cr0_eq == 0) {
                        fn_800139B8(temp_r3_2 + 0x90, (u32) (var_r27 + 0x40), 0U, (u32) (var_r27 + 0x28));
                        M2C_FIELD(temp_r3_2, f32 *, 0xF0) = (f32) M2C_FIELD(var_r27, f32 *, 0x34);
                        M2C_FIELD(temp_r3_2, f32 *, 0xF4) = (f32) M2C_FIELD(var_r27, f32 *, 0x38);
                        M2C_FIELD(temp_r3_2, f32 *, 0xF8) = (f32) M2C_FIELD(var_r27, f32 *, 0x3C);
                        M2C_FIELD(temp_r3_2, s16 *, 0xFC) = temp_r26;
                        M2C_FIELD(temp_r3_2, f32 *, 0x110) = (f32) M2C_FIELD(var_r27, f32 *, 0x28);
                        M2C_FIELD(temp_r3_2, f32 *, 0x114) = (f32) M2C_FIELD(var_r27, f32 *, 0x2C);
                        M2C_FIELD(temp_r3_2, f32 *, 0x118) = (f32) M2C_FIELD(var_r27, f32 *, 0x30);
                        M2C_FIELD(temp_r3_2, s16 *, 0x122) = (s16) M2C_FIELD(var_r27, s16 *, 0x40);
                        M2C_FIELD(temp_r3_2, s16 *, 0x124) = (s16) M2C_FIELD(var_r27, s16 *, 0x42);
                        M2C_FIELD(temp_r3_2, s16 *, 0x126) = (s16) M2C_FIELD(var_r27, s16 *, 0x44);
                    }
                    if (temp_r3_2 != 0) {
                        M2C_FIELD(temp_r3_2, s16 *, 0xEC) = (s16) (s8) M2C_FIELD(var_r27, u8 *, 0x4C);
                        M2C_FIELD(temp_r3_2, s16 *, 0xEE) = (s16) (s8) M2C_FIELD(var_r27, u8 *, 0x4D);
                    }
                    var_r4 = M2C_FIELD(var_r27, u8 **, 0x54);
                    if (temp_r3_2 != 0) {
                        var_r3 = 0;
loop_15:
                        if (var_r3 < 0xF) {
                            temp_r5 = M2C_FIELD(var_r4, M2C_UNK *, 0);
                            if ((s8) temp_r5 != 0) {
                                var_r4 += 1;
                                M2C_FIELD(temp_r3_2 + (var_r3 + 0x12A), M2C_UNK *, 0) = temp_r5;
                                var_r3 += 1;
                                goto loop_15;
                            }
                        }
                        *(temp_r3_2 + (var_r3 + 0x12A)) = 0;
                    }
                }
                M2C_FIELD(temp_r3_2, u8 *, 0x100) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0x100) & 0xFFFFFF3F);
                M2C_FIELD(temp_r3_2, u8 *, 0x100) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0x100) | (((u32) M2C_FIELD(var_r27, s16 *, 6) >> 2U) & 0xC0));
                if ((M2C_FIELD(var_r27, s16 *, 6) & 0x200) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0)) {
                    M2C_FIELD(temp_r3_2, u8 *, 0x100) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0x100) & 0xFFFFFFFE);
                }
                if ((M2C_FIELD(var_r27, s16 *, 6) & 0x100) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0)) {
                    M2C_FIELD(temp_r3_2, u8 *, 0x100) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0x100) & 0xFFFFFFFE);
                }
                var_r27 += 0x58;
                goto loop_25;
            }
        }
    }
    return temp_r3;
}
