#include "types.h"
extern u32 fn_8002C50C();
extern u32 fn_8002D590();
extern u32 fn_8002FC6C();

M2C_UNK fn_8003A450(s32, M2C_UNK *);                /* extern */
f32 fn_8015D214(s32, f32);                          /* extern */
f32 fn_8015EAE8(s32, M2C_UNK *);                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A150;
__declspec(section ".data") extern M2C_UNK lbl_80223470;
__declspec(section ".data") extern M2C_UNK lbl_80223480;
__declspec(section ".data") extern M2C_UNK lbl_80225830;
__declspec(section ".data") extern u8 lbl_8022589C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern const f32 lbl_80387200;
extern const f32 lbl_80387220;
extern const f32 lbl_80387300;

extern M2C_UNK fn_8002BF4C;
extern M2C_UNK fn_8002BEC8;
extern M2C_UNK fn_80030804;
extern M2C_UNK fn_8002C178;
u32 fn_800308B4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK *var_r27_2;
    f32 *var_r25;
    f32 temp_f0;
    f32 temp_f31;
    f32 var_f1;
    s32 *temp_r3;
    s32 var_r0;
    s32 var_r24;
    s8 var_ctr_2;
    s8 var_r4;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_r26;
    u32 var_r27;
    u32 var_r29;
    u32 var_r3;
    u8 *var_r25_2;
    u8 temp_r4;
    u8 *var_r26_2;

    fn_8002010C(arg0, 7U, farg0, farg1);
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0x2040);
    M2C_FIELD(arg0, s16 *, 0xDC) = fn_80067D2C(0x107U, arg0, 0U, arg0 + 0x40, 0x1802U);
    M2C_FIELD(arg0, s16 *, 0x3B4) = fn_80067D2C(0x106U, arg0, 0U, arg0 + 0x40, 0x1001U);
    M2C_FIELD(arg0, s8 *, 0x314) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    if ((s32) arg2 != 0) {
        M2C_FIELD(arg0, u32 (**)(u32), 0x20) = fn_8002FC6C;
        M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_803871F0;
    } else {
        M2C_FIELD(arg0, f32 *, 0x3B0) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((f32) lbl_803871EC)))))))))))))));
        M2C_FIELD(arg0, u32 (**)(u32), 0x20) = fn_8002D590;
    }
    fn_800CAA44(arg0 + 0x80, lbl_80387200);
    M2C_FIELD(arg0, void (**)(), 0x24) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_8002C50C))))))))))))))))))))))))))))))))))));
    M2C_FIELD(arg0, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_8002BF4C);
    M2C_FIELD(arg0, void (**)(void *), 0x28) = (void (*)(void *)) (fn_8002BEC8);
    M2C_FIELD(arg0, s32 (**)(void *), 0xF4) = (int (*)(void *)) (fn_80030804);
    fn_800355EC(arg0 + 0x100);
    M2C_FIELD(arg0, void (**)(s32, s32, s32), 0xC4) = (void (*)(int, int, int)) (fn_8002C178);
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    fn_800324AC(arg0, 0x640U);
    M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) lbl_80387220;
    M2C_FIELD(arg0, f32 *, 0x2BC) = (f32) (lbl_80387300 + lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x358) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x360) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x1FC) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 8);
    fn_8015D1C4();
    fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_80032044(arg0 + 0x40, arg0 + 0x1F4, arg0 + 0x200, fn_8015EAE8(arg0 + 0x200, &lbl_80223480));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(arg0, f32 *, 0x204);
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(arg0, f32 *, 0x208);
    M2C_FIELD(arg0, f32 *, 0x230) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
    M2C_FIELD(arg0, f32 *, 0x234) = (f32) M2C_FIELD(arg0, f32 *, 0x204);
    M2C_FIELD(arg0, f32 *, 0x238) = (f32) M2C_FIELD(arg0, f32 *, 0x208);
    var_f1 = (float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) (fn_8015D214(arg0 + 0x40, lbl_803871EC)))))))))))))))));
    temp_f31 = lbl_803871EC;
    var_r27 = arg0;
    var_r26 = arg0;
    var_r25 = (float *) ((u8 *)&lbl_8020A150 + 0x30);
    var_r24 = 0;
    do {
        var_f1 = M2C_BITWISE(f32, fn_8015EA1C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
        M2C_FIELD(var_r26, f32 *, 0x27C) = temp_f31;
        M2C_FIELD(var_r27, s32 **, 0x178) = NULL;
        temp_r3 = M2C_FIELD(var_r27, s32 **, 0x178);
        if (temp_r3 != NULL) {
            var_r0 = *temp_r3;
        } else {
            var_r0 = -1;
        }
        M2C_FIELD(var_r27, s32 *, 0x17C) = var_r0;
        var_r24 += 1;
        temp_f0 = *var_r25;
        M2C_FIELD(var_r27, f32 *, 0x180) = temp_f31;
        var_r27 += 0xC;
        var_r25 += 4;
        M2C_FIELD(var_r26, f32 *, 0x26C) = temp_f31;
        M2C_FIELD(var_r26, f32 *, 0x28C) = temp_f0;
        var_r26 += 4;
    } while (var_r24 < 4);
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x224) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x228) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x22C) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    fn_8003A450(arg0 + 0x170, &lbl_802A2B50);
    M2C_FIELD(arg0, s8 *, 0x30F) = 0;
    M2C_FIELD(arg0, s32 *, 0x318) = -1;
    M2C_FIELD(arg0, s32 *, 0x31C) = -1;
    M2C_FIELD(arg0, s32 *, 0x320) = -1;
    M2C_FIELD(arg0, s8 *, 0x30C) = -1;
    M2C_FIELD(arg0, s8 *, 0x30A) = 0x22;
    fn_8005E0BC(arg0 + 0x124);
    var_r25_2 = &lbl_8022589C;
    var_r26_2 = (u8 *)&lbl_8020A150 + 0xDC;
    var_r3 = arg0;
    var_r27_2 = &lbl_80225830;
    var_r29 = 0;
    do {
        temp_r4 = *var_r25_2;
        if ((s8) temp_r4 != 0) {
            var_r4 = -(s8) temp_r4;
            if ((s8) temp_r4 < 0) {
                temp_r0 = (u32) var_r4 >> 3U;
                var_ctr = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        var_r3 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10), void **, 0x10), u32 *, 0x10);
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r4 &= 7;
                    if (var_r4 != 0) {
                        goto block_14;
                    }
                } else {
block_14:
                    var_ctr_2 = var_r4;
                    do {
                        var_r3 = M2C_FIELD(var_r3, u32 *, 0x10);
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
        }
        var_r3 = fn_8002AC24(var_r3, arg0, (u32) M2C_FIELD(var_r27_2, s16 *, 0x1A), (u32) var_r26_2, 0U, var_r29);
        var_r29 += 1;
        var_r26_2 += 0x18;
        var_r27_2 += 2;
        var_r25_2 += 1;
    } while ((s32) var_r29 < 0xD);
    return var_r3;
}
