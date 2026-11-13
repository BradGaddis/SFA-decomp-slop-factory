#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_800679D4(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80067A14(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80096F04(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802344E0;
__declspec(section ".data") extern M2C_UNK lbl_802CF7A0;
extern "C" s32 lbl_80385AFC;
extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_803886F4;
extern "C" const f32 lbl_80388718;

extern "C" u32 fn_8009730C(u32 arg0) {
    M2C_UNK *var_r6;
    M2C_UNK *var_r7;
    f32 temp_f4;
    f32 temp_f4_10;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f4_9;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_r30;
    s8 var_r4;
    s8 var_r5;
    u32 temp_r3;
    u32 temp_r4;
    u32 var_r3;
    u8 temp_r3_2;
    u8 temp_r7;
    void *temp_r4_2;

    if ((s16) M2C_FIELD(arg0, s16 *, 0x102) != 0) {
        temp_r4 = (u32) (u64) fn_800679D4((u32) M2C_FIELD(arg0, s16 *, 0x10A), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        if ((s16) M2C_FIELD(arg0, s16 *, 0x104) < (s16) M2C_FIELD(arg0, s16 *, 0x106)) {
            fn_80096F04(arg0 + 0x114, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
            M2C_FIELD(arg0, s16 *, 0x104) = (s16) (M2C_FIELD(arg0, s16 *, 0x104) + 1);
        }
    } else {
        fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0x10A), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        if ((s16) M2C_FIELD(arg0, s16 *, 0x104) > 0) {
            var_r30 = 0;
            var_r7 = &lbl_802CF7A0;
            var_r5 = 5;
loop_12:
            if (var_r5 >= 0) {
                var_r6 = var_r7;
                var_r4 = 4;
loop_10:
                if (var_r4 >= 0) {
                    if ((s8) *((u8 *) (arg0) + ((var_r5 * 0x3C) + (var_r4 * 0xC) + 0x11C)) == 3) {
                        M2C_FIELD(var_r6, s8 *, 0) = var_r4;
                        var_r30 += 1;
                        var_r7 += 2;
                        M2C_FIELD(var_r6, s8 *, 1) = var_r5;
                        var_r6 += 2;
                        if ((var_r30 >= 0x10) != 0) {
                            var_r4 = -1;
                            var_r5 = -1;
                        }
                    }
                    var_r4 -= 1;
                    goto loop_10;
                }
                var_r5 -= 1;
                goto loop_12;
            }
            if (var_r30 > 0) {
                temp_r6 = ((s32) (var_r30 * fn_80015AFC(2U)) >> 8) * 2;
                temp_r7 = *((u8 *)&lbl_802CF7A0 + temp_r6);
                temp_r3_2 = M2C_FIELD(((u8 *)&lbl_802CF7A0 + temp_r6), u8 *, 1);
                temp_r4_2 = (void *) (arg0 + ((s8) temp_r3_2 * 0x3C) + ((s8) temp_r7 * 0xC));
                M2C_FIELD(temp_r4_2, s8 *, 0x11D) = 0;
                M2C_FIELD(temp_r4_2, u8 *, 0x11C) = (u8) *((u8 *)&lbl_802344E0 + ((s8) temp_r3_2 * 5) + (s8) temp_r7);
            }
            M2C_FIELD(arg0, s16 *, 0x104) = (s16) (M2C_FIELD(arg0, s16 *, 0x104) - 1);
        }
    }
    var_r3 = arg0;
    var_ctr = 6;
    do {
        temp_f4 = M2C_FIELD(var_r3, f32 *, 0x114);
        M2C_FIELD(var_r3, f32 *, 0x114) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x11D) - temp_f4))) + temp_f4);
        temp_f4_2 = M2C_FIELD(var_r3, f32 *, 0x118);
        M2C_FIELD(var_r3, f32 *, 0x118) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x11D) - temp_f4_2))) + temp_f4_2);
        temp_f4_3 = M2C_FIELD(var_r3, f32 *, 0x120);
        M2C_FIELD(var_r3, f32 *, 0x120) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x129) - temp_f4_3))) + temp_f4_3);
        temp_f4_4 = M2C_FIELD(var_r3, f32 *, 0x124);
        M2C_FIELD(var_r3, f32 *, 0x124) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x129) - temp_f4_4))) + temp_f4_4);
        temp_f4_5 = M2C_FIELD(var_r3, f32 *, 0x12C);
        M2C_FIELD(var_r3, f32 *, 0x12C) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x135) - temp_f4_5))) + temp_f4_5);
        temp_f4_6 = M2C_FIELD(var_r3, f32 *, 0x130);
        M2C_FIELD(var_r3, f32 *, 0x130) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x135) - temp_f4_6))) + temp_f4_6);
        temp_f4_7 = M2C_FIELD(var_r3, f32 *, 0x138);
        M2C_FIELD(var_r3, f32 *, 0x138) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x141) - temp_f4_7))) + temp_f4_7);
        temp_f4_8 = M2C_FIELD(var_r3, f32 *, 0x13C);
        M2C_FIELD(var_r3, f32 *, 0x13C) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x141) - temp_f4_8))) + temp_f4_8);
        temp_f4_9 = M2C_FIELD(var_r3, f32 *, 0x144);
        M2C_FIELD(var_r3, f32 *, 0x144) = (f32) ((lbl_80385B00 * (lbl_803886F4 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x14D) - temp_f4_9))) + temp_f4_9);
        temp_f4_10 = M2C_FIELD(var_r3, f32 *, 0x148);
        M2C_FIELD(var_r3, f32 *, 0x148) = (f32) ((lbl_80385B00 * (lbl_80388718 * ((f32) (s8) M2C_FIELD(var_r3, u8 *, 0x14D) - temp_f4_10))) + temp_f4_10);
        var_r3 += 0x3C;
        var_ctr -= 1;
    } while (var_ctr != 0);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x10C);
    M2C_FIELD(arg0, u32 *, 0x10C) = (u32) (temp_r3 + lbl_80385AFC);
    return temp_r3;
}
