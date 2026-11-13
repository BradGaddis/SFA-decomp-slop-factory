#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800134B4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016D70(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80017F98(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80070A88(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8009A75C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016106C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80162610(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8021D1B0;
__declspec(section ".data") extern M2C_UNK lbl_80234CA4;
extern "C" M2C_UNK lbl_80385480;
extern "C" M2C_UNK lbl_80385E0C;
extern "C" const f32 lbl_803888C4;
extern "C" const f32 lbl_80388918;
extern "C" const f32 lbl_80388924;

extern "C" void fn_8009B9E8(u32 arg0) {
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    s16 temp_r26_2;
    s16 temp_r3;
    s32 temp_r26;
    u32 phi_r29_2;
    s32 temp_r27_2;
    s32 temp_r29;
    s32 temp_r30;
    u32 phi_r28;
    s32 phi_r30;
    s32 phi_r26;
    s32 phi_r27;
    u8 *phi_r28_2;
    s32 phi_r29;
    s32 temp_r27;
    u32 phi_r28_3;
    f32 phi_f1;
    s32 phi_r30_2;

    temp_f31 = lbl_803888C4;
    phi_r28 = arg0;
    phi_r27 = 0;
    do {
        if ((fn_80070A88((void *)0xE97, phi_r28 + 0xD4, M2C_ERROR(/* Read from unset register $r5 */)) * M2C_FIELD(arg0, f32 *, 0x134)) > temp_f31) {
            fn_80162610(0);
            fn_8016106C(0xE97, 3);
            fn_80016D70(0xE97, phi_r28 + 0xD4, M2C_ERROR(/* Read from unset register $r5 */));
            phi_r30 = (s32) &lbl_80234CA4;
            phi_r26 = 0;
            do {
                fn_800139B8((s32) &sp8, (s32) &lbl_80385480, 4, phi_r30);
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_80016D70(0xE96, (s32) &sp8, M2C_ERROR(/* Read from unset register $r5 */));
                temp_r26 = phi_r26 + 1;
                phi_r30 += 0xC;
                phi_r26 = temp_r26;
            } while (temp_r26 < 3);
        }
        temp_r27 = phi_r27 + 1;
        phi_r28 += 0x30;
        phi_r27 = temp_r27;
    } while (temp_r27 < 2);
    fn_8009A75C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x150) != 0) {
        temp_f31_2 = lbl_803888C4;
        phi_r28_2 = (unsigned char *) ((void *) arg0);
        phi_r29 = 0;
        do {
            temp_r26_2 = M2C_FIELD(phi_r28_2, s16 *, 0x154);
            if (fn_80070A88((void *) temp_r26_2, (s32) &lbl_8021D1B0, M2C_ERROR(/* Read from unset register $r5 */)) > temp_f31_2) {
                fn_80016D70((s32) temp_r26_2, (s32) &lbl_8021D1B0, M2C_ERROR(/* Read from unset register $r5 */));
            }
            temp_r29 = phi_r29 + 1;
            phi_r28_2 += 2;
            phi_r29 = temp_r29;
        } while (temp_r29 < 4);
        if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 3) != 0) {
            temp_r3 = M2C_FIELD(arg0, s16 *, 0x1CC);
            if (temp_r3 != 0) {
                temp_f31_3 = lbl_803888C4;
                temp_r27_2 = temp_r3 >> 8;
  phi_r29_2 = arg0;
   phi_r28_3 = arg0;
                phi_r30_2 = 0;
                do {
                    fn_800139B8((s32) &sp8, phi_r29_2 + 0x1A8, 4, phi_r28_3 + 0x160);
                    /* add `extern f32 fn_80070A88(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_f1 = fn_80070A88((void *)0xE87, (s32) &sp8, M2C_ERROR(/* Read from unset register $r5 */));
                    phi_f1 = temp_f1;
                    if ((temp_r27_2 > 0) && (temp_r27_2 < 0x3C)) {
                        phi_f1 = temp_f1 * ((f32) temp_r27_2 / lbl_80388918);
                    }
                    if (phi_f1 > temp_f31_3) {
                        fn_80016D70(0xE87, (s32) &sp8, M2C_ERROR(/* Read from unset register $r5 */));
                    }
                    temp_r30 = phi_r30_2 + 1;
                    phi_r29_2 += 6;
                    phi_r28_3 += 0xC;
                    phi_r30_2 = temp_r30;
                } while (temp_r30 < 3);
            }
        }
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x144);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f2 == lbl_803888C4) {
        fn_80017F98(((s32) (lbl_80388924 * temp_f2) << 0x18) | 0xF00000 | 0xF0F0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    }
}
