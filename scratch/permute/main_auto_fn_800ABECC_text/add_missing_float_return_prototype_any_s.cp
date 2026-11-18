#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001B188(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8009F818(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800A9104(M2C_UNK);
extern "C" M2C_UNK fn_800B0074(M2C_UNK);
extern "C" M2C_UNK fn_800B0514(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);
extern "C" M2C_UNK fn_8017AF20(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" s32 fn_8009F84C(M2C_UNK, void *);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802D1D60;
__declspec(section ".data") extern M2C_UNK lbl_802D1FE0;
extern "C" u32 lbl_80385AE0;
extern "C" u8 *lbl_80386040;

extern "C" u32 fn_800ABECC(u32 arg0) {
    u32 sp8;
    M2C_UNK *var_r5;
    s32 var_r29;
    s32 temp_r27;
    s32 temp_r30;
    s32 temp_r0;
    s32 var_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 var_r27;
    u32 var_r28;
    u32 var_r31_2;
    u32 var_r7;

    M2C_FIELD(arg0, s32 *, 0x248) = (s32) *((u8 *)&lbl_802D1D60 + ((s8) M2C_FIELD(arg0, u8 *, 0x8A) * 8));
    fn_8001B188(M2C_FIELD(arg0, s32 *, 0x248), (s32) &lbl_802D1FE0, 0x80, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    var_r7 = 0U;
    var_r5 = &lbl_802D1FE0;
    temp_r30 = ((M2C_FIELD(&lbl_802D1FE0, s32 *, 8) - M2C_FIELD(&lbl_802D1FE0, s32 *, 4)) + 0x1F) & 0xFFFFFFE0;
    temp_r27 = ((M2C_FIELD(((u8 *)&lbl_802D1D60 + ((s8) M2C_FIELD(arg0, u8 *, 0x8A) * 8)), s32 *, 4) - M2C_FIELD(&lbl_802D1FE0, s32 *, 8)) + 0x1F) & 0xFFFFFFE0;
    goto loop_2;
block_1:
    var_r7 += 1;
    var_r5 += 4;
    M2C_FIELD(var_r5, s32 *, 4) = (s32) (M2C_FIELD(var_r5, s32 *, 4) + M2C_FIELD(arg0, s32 *, 0x248));
loop_2:
    if (var_r7 < (u32) M2C_FIELD(&lbl_802D1FE0, u32 *, 0)) {
        goto block_1;
    }
    temp_r3 = fn_8015FFD4(temp_r30);
    if (temp_r3 != 0) {
        goto block_5;
    }
    return -1U;
block_5:
    fn_8001B188(M2C_FIELD(&lbl_802D1FE0, s32 *, 4), (s32) temp_r3, temp_r30, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_8009F818((s32) temp_r3, 0);
    fn_8017AF20(M2C_ERROR(/* Read from unset register $r3 */), 0U, 0U, 0xFAU);
    fn_80160030((s32) temp_r3);
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8015FFD4(temp_r27);
    if (temp_r3_2 != 0) {
        goto block_7;
    }
    return -1U;
block_7:
    sp8 = lbl_80385AE0;
    fn_8001B188(M2C_FIELD(&lbl_802D1FE0, s32 *, 8), (s32) temp_r3_2, temp_r27, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    sp8 = lbl_80385AE0;
    fn_8009F818((s32) temp_r3_2, 0);
    M2C_FIELD(lbl_80386040, s32 *, 0x58) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x58), 0);
    M2C_FIELD(lbl_80386040, s32 *, 0x5C) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
    fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x58), 1);
    M2C_FIELD(lbl_80386040, s32 *, 0x58) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
    var_r28 = 0U;
    var_r27 = 0;
    M2C_FIELD(lbl_80386040, u32 *, 0x124) = (u32) (fn_8009F84C(temp_r3_2,(void *)(lbl_80386040)) - 1);
    var_r31 = 0;
    goto loop_11;
block_8:
    fn_8009F818((s32) temp_r3_2, var_r28 + 1);
    temp_r0 = var_r31 + 0x130;
    *(lbl_80386040 + temp_r0) = M2C_ERROR(/* Read from unset register $r3 */);
    fn_800B0514(*(lbl_80386040 + temp_r0), 0x186A0U, (u32) &sp8);
    if (sp8 <= var_r27) {
        goto block_10;
    }
    var_r27 = sp8;
block_10:
    var_r31 += 4;
    var_r28 += 1;
loop_11:
    if (var_r28 < (u32) M2C_FIELD(lbl_80386040, u32 *, 0x124)) {
        goto block_8;
    }
    if (var_r27 == 0) {
        goto block_20;
    }
    temp_r3_3 = fn_8015FFD4(var_r27 << 7);
    M2C_FIELD(lbl_80386040, u32 *, 0x1F4) = temp_r3_3;
    if (temp_r3_3 != 0) {
        goto block_15;
    }
    return -2U;
block_15:
    temp_r3_4 = fn_8015FFD4((var_r27 * 2) << 5);
    M2C_FIELD(lbl_80386040, u32 *, 0x1F8) = temp_r3_4;
    if (temp_r3_4 != 0) {
        goto block_17;
    }
    fn_80160030((s32) M2C_FIELD(lbl_80386040, u32 *, 0x1F4));
    return -3U;
block_17:
    var_r31_2 = 0U;
    var_r29 = 0;
    goto loop_19;
block_18:
    fn_800B0074(*(lbl_80386040 + (var_r29 + 0x130)));
    var_r29 += 4;
    var_r31_2 += 1;
loop_19:
    if (var_r31_2 < (u32) M2C_FIELD(lbl_80386040, u32 *, 0x124)) {
        goto block_18;
    }
block_20:
    M2C_FIELD(lbl_80386040, u32 *, 0x23C) = temp_r3_2;
    return 1U;
}
