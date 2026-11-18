#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80234AAC;
__declspec(section ".data") extern M2C_UNK lbl_80234BA8;
extern s32 lbl_80385AE8;
extern void *lbl_80385DD0;
extern s32 lbl_80385DE4;
extern const f32 lbl_803888B0;
extern const f32 lbl_803888B4;
extern const f32 lbl_803888B8;
extern f32 lbl_803888BC;
extern const f32 lbl_803888C4;

void fn_8009A75C(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp9C;
    s32 sp98;
    s16 temp_r3_2;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    M2C_UNK sp10;
    s16 spC;
    s32 var_r31;
    s16 sp8;
    M2C_UNK *var_r30;
    f32 temp_f29;
    f32 temp_f31;
    f32 var_f30;
    s16 temp_r0;
    M2C_UNK sp40;
    s16 temp_r3_4;
    s16 var_r4;
    s32 temp_r25;
    s32 var_r29;
    s16 spA;
    u32 var_r26;
    void *temp_r3;
    void *temp_r3_3;
    u8 *var_r27;
    void *temp_r28;

    temp_r3 = M2C_FIELD(lbl_80385DD0, void **, 8);
    var_r27 = M2C_FIELD(temp_r3, void **, 0x314);
    var_r26 = M2C_FIELD(temp_r3, u32 *, 0x318);
    if (var_r27 != NULL) {
        if (var_r26 == 0U) {
            return;
        }
        temp_f31 = lbl_803888C4;
        var_r30 = &lbl_80234BA8;
        var_r29 = 0;
        var_r31 = 0;
        do {
            temp_r25 = lbl_80385DE4 + var_r31;
            fn_800139B8((s32) &sp40, (s32) var_r26, 2, (s32) var_r27);
            temp_r28 = (void *)(var_r29 + 0xE9A);
            if ((s16) M2C_FIELD(var_r30, s16 *, 0) != 1) {
                spC = 0;
                spA = 0;
                sp8 = (s16) ((f32) temp_r25 * ((f32) M2C_FIELD(var_r30, s16 *, 2) * lbl_803888B0));
                var_f30 = lbl_803888B4 - fn_8015EFD0((s32) ((f32) temp_r25 * ((f32) M2C_FIELD(var_r30, s16 *, 4) * lbl_803888B0)));
                if (var_f30 < lbl_803888B8) {
                    var_f30 = lbl_803888B8;
                } else if (var_f30 > lbl_803888BC) {
                    var_f30 = lbl_803888BC;
                }
                temp_f29 = lbl_803888BC - var_f30;
                fn_800139B8((s32) &sp10, (s32) &sp8, 0, 0);
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                temp_r3_2 = M2C_FIELD(var_r30, s16 *, 6);
                if (temp_r3_2 != 0) {
                    temp_r3_3 = (u8 *);
                    temp_r3_3 = temp_r3_3 & lbl_80234AAC + ((temp_r3_2 - 1) * 0xC);
                    sp34 = (M2C_FIELD(var_r27, f32 *, 0) * temp_f29) + (var_f30 * M2C_FIELD(temp_r3_3, f32 *, 0));
                    sp38 = (M2C_FIELD(var_r27, f32 *, 4) * temp_f29) + (var_f30 * M2C_FIELD(temp_r3_3, f32 *, 4));
                    sp3C = (M2C_FIELD(var_r27, f32 *, 8) * temp_f29) + (var_f30 * M2C_FIELD(temp_r3_3, f32 *, 8));
                }
            } else {
                sp9C = temp_r25 ^ 0x80000000;
                sp98 = 0x43300000;
                temp_r0 = (s16) ((f32) temp_r25 * ((f32) M2C_FIELD(var_r30, s16 *, 2) * lbl_803888B0));
                sp8 = temp_r0;
                temp_r3_4 = temp_r0 & 0xC000;
                var_r4 = temp_r3_4;
                if (temp_r0 & 0x2000) {
                    var_r4 = temp_r3_4 + ((temp_r0 * 2) & 0x3FFE);
                }
                sp8 = var_r4;
                spC = 0;
                spA = 0;
                fn_800139B8((s32) &sp10, (s32) &sp8, 0, 0);
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            if (fn_80070A88(temp_r28, (s32) &sp10, M2C_ERROR(/* Read from unset register $r5 */)) > temp_f31) {
                if (lbl_80385AE8 & 1) {

                }
                fn_8016106C((s32) temp_r28, 3);
                fn_80016D70((s32) temp_r28, (s32) &sp10, M2C_ERROR(/* Read from unset register $r5 */));
            }
            var_r29 += 1;
            var_r27 += 0xC;
            var_r31 += 0x1000;
            var_r30 += 8;
            var_r26 += 6;
        } while (var_r29 < 0x17);
    }
}
