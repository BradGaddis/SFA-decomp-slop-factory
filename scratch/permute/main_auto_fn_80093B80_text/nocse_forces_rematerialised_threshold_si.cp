#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80092630(M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, f32, f32, f32, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802C9640;
__declspec(section ".data") extern M2C_UNK lbl_802CBFF0;
__declspec(section ".data") extern M2C_UNK lbl_802CC4F0;
extern "C" const f32 lbl_8038864C;
extern "C" const f32 lbl_80388658;

extern "C" u32 fn_80093B80(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    M2C_UNK *var_r10;
    M2C_UNK *var_r3;
    s16 temp_r3_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_r0;
    s16 temp_r20;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_2;
    s16 temp_r24;
    s16 temp_r25;
    s16 temp_r26;
    s16 temp_r3;
    s16 temp_r3_2;
    M2C_UNK *var_r9;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r5;
    s16 temp_r6;
    s16 temp_r6_2;
    s16 temp_r7;
    s16 temp_r7_2;
    s16 var_ctr;
    s32 var_r6;
    u32 var_r4;
    u32 var_r5;
    u8 *var_r31;

    temp_r6 = M2C_FIELD(arg2, s16 *, 0xA);
    if ((u32) *((u8 *)&lbl_802C9640 + (temp_r6 * 4)) != 0U) {
        goto block_2;
    }
    return -1U;
block_2:
    temp_f1 = M2C_FIELD(arg2, f32 *, 0x10);
    if (temp_f1 < lbl_80388658) {
        goto block_4;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    keep the source, add -opt nocse so lbl_8038864C is reloaded per chain {
        goto block_9;
    }
block_4:
    fn_80092630((u32) &lbl_802CBFF0, (u32) temp_r6, (u32) M2C_FIELD(arg2, s16 *, 4), M2C_FIELD(arg2, f32 *, 0x18), farg1, farg2, farg3, farg4, farg5, M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r3 = M2C_FIELD(arg2, s16 *, 6);
    if (temp_r3 < 0) {
        goto block_24;
    }
    if (M2C_FIELD((M2C_FIELD(arg2, s32 *, 0) + (temp_r3 * 0xC)), s16 *, 0xA) & 1) {
        goto block_7;
    }
    M2C_FIELD(&lbl_802CBFF0, f32 *, 0) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CBFF0, f32 *, 4) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CBFF0, f32 *, 8) = (f32) lbl_80388658;
block_7:
    if (M2C_FIELD((M2C_FIELD(arg2, s32 *, 0) + (M2C_FIELD(arg2, s16 *, 6) * 0xC)), s16 *, 0xA) & 2) {
        goto block_24;
    }
    M2C_FIELD(&lbl_802CBFF0, s16 *, 0xC) = 0;
    M2C_FIELD(&lbl_802CBFF0, s16 *, 0xE) = 0;
    M2C_FIELD(&lbl_802CBFF0, s16 *, 0x10) = 0;
    goto block_24;
block_9:
    fn_80092630((u32) &lbl_802CC4F0, (u32) temp_r6, (u32) M2C_FIELD(arg2, s16 *, 4), M2C_FIELD(arg2, f32 *, 0x18), farg1, farg2, farg3, farg4, farg5, M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r31 = (u8 *)&lbl_802CC4F0 + 0x500;
    fn_80092630((u32) var_r31, (u32) M2C_FIELD(arg2, s16 *, 0xC), (u32) M2C_FIELD(arg2, s16 *, 4), M2C_FIELD(arg2, f32 *, 0x1C), (f32)(M2C_ERROR(/* Read from unset register $f2 */)) , (f32)(M2C_ERROR(/* Read from unset register $f3 */)) , (f32)(M2C_ERROR(/* Read from unset register $f4 */)) , (f32)(M2C_ERROR(/* Read from unset register $f5 */)) , (f32)(M2C_ERROR(/* Read from unset register $f6 */)) , M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r3_2 = M2C_FIELD(arg2, s16 *, 6);
    if (temp_r3_2 < 0) {
        goto block_14;
    }
    if (M2C_FIELD((M2C_FIELD(arg2, s32 *, 0) + (temp_r3_2 * 0xC)), s16 *, 0xA) & 1) {
        goto block_12;
    }
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 4) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 8) = (f32) lbl_80388658;
block_12:
    if (M2C_FIELD((M2C_FIELD(arg2, s32 *, 0) + (M2C_FIELD(arg2, s16 *, 6) * 0xC)), s16 *, 0xA) & 2) {
        goto block_14;
    }
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0xC) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0xE) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x10) = 0;
block_14:
    temp_r3_3 = M2C_FIELD(arg2, s16 *, 8);
    if (temp_r3_3 < 0) {
        goto block_19;
    }
    if (M2C_FIELD((M2C_FIELD(arg2, s32 *, 0) + (temp_r3_3 * 0xC)), s16 *, 0xA) & 1) {
        goto block_17;
    }
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0x500) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0x504) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0x508) = (f32) lbl_80388658;
block_17:
    if (M2C_FIELD((M2C_FIELD(arg2, s32 *, 0) + (M2C_FIELD(arg2, s16 *, 8) * 0xC)), s16 *, 0xA) & 2) {
        goto block_19;
    }
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x50C) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x50E) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x510) = 0;
block_19:
    temp_f1_2 = M2C_FIELD(arg2, f32 *, 0x10);
    var_r10 = &lbl_802CC4F0;
    temp_r0 = M2C_FIELD(arg2, s16 *, 4);
    var_r9 = &lbl_802CBFF0;
    temp_f0 = lbl_8038864C - temp_f1_2;
    var_ctr = temp_r0;
    if (temp_r0 <= 0) {
        goto block_24;
    }
loop_20:
    temp_r25 = M2C_FIELD(var_r31, s16 *, 0x10);
    temp_r24 = M2C_FIELD(var_r31, s16 *, 0xC);
    temp_r26 = M2C_FIELD(var_r31, s16 *, 0xE);
    temp_r0_2 = temp_r25 + 0x8000;
    temp_r4 = 0x8000 - temp_r26;
    temp_r6_2 = M2C_FIELD(var_r10, s16 *, 0xE);
    temp_r3_4 = temp_r24 + 0x8000;
    temp_r7 = M2C_FIELD(var_r10, s16 *, 0x10);
    temp_r3_5 = temp_r6_2 - temp_r4;
    temp_r5 = temp_r6_2 - temp_r26;
    temp_r0_3 = temp_r7 - temp_r0_2;
    temp_r20 = M2C_FIELD(var_r10, s16 *, 0xC);
    temp_r4_2 = temp_r7 - temp_r25;
    temp_r7_2 = temp_r20 - temp_r24;
    temp_r4_3 = temp_r20 - temp_r3_4;
    M2C_FIELD(var_r9, f32 *, 0) = (f32) ((M2C_FIELD(var_r31, f32 *, 0) * temp_f0) + (M2C_FIELD(var_r10, f32 *, 0) * temp_f1_2));
    M2C_FIELD(var_r9, f32 *, 4) = (f32) ((M2C_FIELD(var_r31, f32 *, 4) * temp_f0) + (M2C_FIELD(var_r10, f32 *, 4) * temp_f1_2));
    M2C_FIELD(var_r9, f32 *, 8) = (f32) ((M2C_FIELD(var_r31, f32 *, 8) * temp_f0) + (M2C_FIELD(var_r10, f32 *, 8) * temp_f1_2));
    if ((u32) ((temp_r7_2 * temp_r7_2) + ((temp_r5 * temp_r5) + (temp_r4_2 * temp_r4_2))) >= (u32) ((temp_r4_3 * temp_r4_3) + ((temp_r3_5 * temp_r3_5) + (temp_r0_3 * temp_r0_3)))) {
        goto block_22;
    }
    M2C_FIELD(var_r9, s16 *, 0xC) = (s16) (((f32) temp_r7_2 * temp_f1_2) + (f32) temp_r24);
    M2C_FIELD(var_r9, s16 *, 0xE) = (s16) (((f32) temp_r5 * temp_f1_2) + (f32) temp_r26);
    M2C_FIELD(var_r9, s16 *, 0x10) = (s16) (((f32) temp_r4_2 * temp_f1_2) + (f32) temp_r25);
    goto block_23;
block_22:
    M2C_FIELD(var_r9, s16 *, 0xC) = (s16) (((f32) temp_r4_3 * temp_f1_2) + (f32) temp_r3_4);
    M2C_FIELD(var_r9, s16 *, 0xE) = (s16) (((f32) temp_r3_5 * temp_f1_2) + (f32) temp_r4);
    M2C_FIELD(var_r9, s16 *, 0x10) = (s16) (((f32) temp_r0_3 * temp_f1_2) + (f32) temp_r0_2);
block_23:
    var_r31 += 0x14;
    var_r10 += 0x14;
    var_r9 += 0x14;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_20;
    }
block_24:
    var_r3 = &lbl_802CBFF0;
    var_r4 = arg0;
    var_r5 = arg1;
    var_r6 = 0;
    if (arg1 == 0) {
        goto loop_31;
    }
    goto loop_27;
block_26:
    var_r6 += 1;
    M2C_FIELD(var_r4, s16 *, 0) = (s16) M2C_FIELD(var_r3, s16 *, 0xC);
    M2C_FIELD(var_r4, s16 *, 2) = (s16) M2C_FIELD(var_r3, s16 *, 0xE);
    M2C_FIELD(var_r4, s16 *, 4) = (s16) M2C_FIELD(var_r3, s16 *, 0x10);
    var_r4 += 6;
    M2C_FIELD(var_r5, f32 *, 0) = (f32) M2C_FIELD(var_r3, f32 *, 0);
    M2C_FIELD(var_r5, f32 *, 4) = (f32) M2C_FIELD(var_r3, f32 *, 4);
    temp_f0_2 = M2C_FIELD(var_r3, f32 *, 8);
    var_r3 += 0x14;
    M2C_FIELD(var_r5, f32 *, 8) = temp_f0_2;
    var_r5 += 0xC;
loop_27:
    if (var_r6 < (s16) M2C_FIELD(arg2, s16 *, 4)) {
        goto block_26;
    }
    goto block_32;
block_30:
    var_r6 += 1;
    M2C_FIELD(var_r4, s16 *, 0) = (s16) M2C_FIELD(var_r3, s16 *, 0xC);
    M2C_FIELD(var_r4, s16 *, 2) = (s16) M2C_FIELD(var_r3, s16 *, 0xE);
    temp_r0_4 = M2C_FIELD(var_r3, s16 *, 0x10);
    var_r3 += 0x14;
    M2C_FIELD(var_r4, s16 *, 4) = temp_r0_4;
    var_r4 += 6;
loop_31:
    if (var_r6 < (s16) M2C_FIELD(arg2, s16 *, 4)) {
        goto block_30;
    }
block_32:
    return 0U;
}
