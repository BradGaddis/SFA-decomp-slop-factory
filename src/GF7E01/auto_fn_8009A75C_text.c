#include "types.h"

extern f32 fn_8015EFD0(s32);
extern f32 fn_80070A88(s32, s32, f32);
extern void fn_80016D70(s32, s32, f32);
extern void fn_8016106C(s32, s32);
extern M2C_UNK fn_800139B8(s32, s32, s32, s32);
extern M2C_UNK fn_800134B4(s32, s32, s32);

__declspec(section ".data") extern M2C_UNK lbl_80234AAC;
__declspec(section ".data") extern M2C_UNK lbl_80234BA8;
extern s32 lbl_80385AE8;
extern void *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern const f32 lbl_803888B0;
extern const f32 lbl_803888C4;
extern const f32 lbl_803888B8;
extern f32 lbl_803888B4;
extern f32 lbl_803888BC;
extern const f32 lbl_803888C0;
extern const f32 lbl_803888C8;
extern const f64 lbl_803888D0;

void fn_8009A75C(void) {
    u32 sp9C;
    u32 sp98;
    s16 temp_r3_2;
    f32 temp_f0;
    M2C_UNK sp40[12];
    M2C_UNK sp10[12];
    f32 temp_f31;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f30;
    f32 temp_f29;
    u32 var_r31;
    s16 *var_r30;
    s32 var_r29;
    u32 temp_r28;
    u8 *var_r27;
    u32 var_r26;
    u32 temp_r25;
    s16 temp_r0;
    s16 temp_r3_4;
    s16 var_r4;
    void *temp_r3;
    void *temp_r3_3;
    M2C_UNK *temp_r3_5;
    s16 sp8[3];

    temp_r3 = M2C_FIELD(lbl_80385DD0, void **, 8);
    var_r27 = M2C_FIELD(temp_r3, void **, 0x314);
    var_r26 = M2C_FIELD(temp_r3, u32 *, 0x318);
    if (var_r27 == NULL) {
        return;
    }
    if (var_r26 != 0U) {
        temp_f31 = lbl_803888C4;
        var_r30 = (s16 *)&lbl_80234BA8;
        var_r29 = 0;
        var_r31 = 0;
        do {
            temp_r25 = lbl_80385DE4 + var_r31;
            fn_800139B8((s32) sp40, (s32) var_r26, 2, (s32) var_r27);
            temp_r28 = var_r29 + 0xE9A;
            if (var_r30[0] != 1) {
                temp_f1 = (f32) var_r30[1] * lbl_803888B0;
                temp_f2 = (f32) var_r30[2] * lbl_803888B0;
                sp8[1] = 0;
                sp8[2] = 0;
                sp8[0] = (s16) ((f32) temp_r25 * temp_f1);
                var_f30 = lbl_803888B4 - fn_8015EFD0((s32) ((f32) temp_r25 * temp_f2));
                temp_f0 = lbl_803888B8;
                if (var_f30 < temp_f0) {
                    var_f30 = temp_f0;
                } else {
                    temp_f0 = lbl_803888BC;
                    if (var_f30 > temp_f0) {
                        var_f30 = temp_f0;
                    }
                }
                temp_f29 = lbl_803888BC - var_f30;
                fn_800139B8((s32) sp10, (s32) sp8, 0, 0);
                temp_r3_5 = sp10;
                fn_800134B4((s32) temp_r3_5, (s32) temp_r3_5, (s32) sp40);
                temp_r3_2 = var_r30[3];
                if (temp_r3_2 != 0) {
                    temp_r3_3 = (u8 *)&lbl_80234AAC + ((temp_r3_2 - 1) * 0xC);
                    M2C_FIELD(sp10, f32 *, 0x24) = __fmadds(M2C_FIELD(var_r27, f32 *, 0), temp_f29, var_f30 * M2C_FIELD(temp_r3_3, f32 *, 0));
                    M2C_FIELD(sp10, f32 *, 0x28) = __fmadds(M2C_FIELD(var_r27, f32 *, 4), temp_f29, var_f30 * M2C_FIELD(temp_r3_3, f32 *, 4));
                    M2C_FIELD(sp10, f32 *, 0x2C) = __fmadds(M2C_FIELD(var_r27, f32 *, 8), temp_f29, var_f30 * M2C_FIELD(temp_r3_3, f32 *, 8));
                }
            } else {
                sp9C = temp_r25 ^ 0x80000000;
                sp98 = 0x43300000;
                temp_f1 = (f32) var_r30[1] * lbl_803888B0;
                temp_r0 = (s16) ((f32) temp_r25 * temp_f1);
                sp8[0] = temp_r0;
                temp_r3_4 = temp_r0 & 0xC000;
                var_r4 = temp_r3_4;
                if (temp_r0 & 0x2000) {
                    var_r4 = temp_r3_4 + ((temp_r0 * 2) & 0x3FFE);
                }
                sp8[0] = var_r4;
                sp8[2] = 0;
                sp8[1] = 0;
                fn_800139B8((s32) sp10, (s32) sp8, 0, 0);
                temp_r3_5 = sp10;
                fn_800134B4((s32) temp_r3_5, (s32) temp_r3_5, (s32) sp40);
            }
            var_f30 = fn_80070A88(temp_r28, (s32) sp10, lbl_803888C0);
            if (var_f30 > temp_f31) {
                if (lbl_80385AE8 & 1) {
                    var_f30 = var_f30 * lbl_803888C8;
                }
                fn_8016106C(temp_r28, 3);
                fn_80016D70(temp_r28, (s32) sp10, var_f30);
            }
            var_r29 += 1;
            var_r27 += 0xC;
            var_r31 += 0x1000;
            var_r30 += 4;
            var_r26 += 6;
        } while (var_r29 < 0x17);
    }
}
