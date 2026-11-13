#include "types.h"

extern M2C_UNK fn_8012D470();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FBAC0;
extern u32 lbl_80386A44;

u32 fn_80176A14(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 sp8;
    s32 temp_r3;
    s32 var_r0;
    u32 temp_r27;
    u32 var_r26;
    u32 var_r28;
    u32 var_r29;

    var_r26 = arg2;
    sp8 = farg0;
    temp_r27 = var_r26;
    temp_r3 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_4;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_10;
    }
    if (temp_r3 == 0) {
        goto block_7;
    }
    goto block_10;
block_4:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_6;
    }
    var_r0 = 1;
    goto block_11;
block_6:
    var_r0 = 2;
    goto block_11;
block_7:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_9;
    }
    var_r0 = 5;
    goto block_11;
block_9:
    var_r0 = 3;
    goto block_11;
block_10:
    var_r0 = 4;
block_11:
    if (var_r0 != 1) {
        goto block_13;
    }
    return -1U;
block_13:
    if ((u32) M2C_FIELD(&lbl_802FBAC0, u32 *, 0) < (u32) lbl_80386A44) {
        goto block_15;
    }
    return -1U;
block_15:
    var_r29 = arg0;
    var_r28 = 0U;
    goto loop_19;
block_16:
    if (!(var_r26 & 1)) {
        goto block_18;
    }
    DCFlushRangeNoSync(M2C_FIELD(var_r29, void **, 0), M2C_FIELD(var_r29, s32 *, 4));
block_18:
    var_r26 = var_r26 >> 1U;
    var_r29 += 8;
    var_r28 += 1;
loop_19:
    if (var_r28 < arg1) {
        goto block_16;
    }
    if (temp_r27 == 0) {
        goto block_22;
    }
    fn_8012D470();
block_22:
    *(M2C_FIELD(&lbl_802FBAC0, u8 ***, 0x1C) + (M2C_FIELD(&lbl_802FBAC0, u32 *, 0) * 8)) = (unsigned char *)(u32) farg0;
    M2C_FIELD((M2C_FIELD(&lbl_802FBAC0, u32 *, 0x1C) + (M2C_FIELD(&lbl_802FBAC0, u32 *, 0) * 8)), u32 *, 4) = fn_80175658(arg0, arg1, M2C_FIELD(&lbl_802FBAC0, u32 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(&lbl_802FBAC0, u32 *, 0) = (u32) (M2C_FIELD(&lbl_802FBAC0, u32 *, 0) + 1);
    return 0U;
}
