#include "types.h"

extern s32 fn_4_3CE0();               /* extern */
__declspec(section ".data") extern u32 lbl_4_bss_270;
__declspec(section ".data") extern M2C_UNK lbl_4_bss_274;
__declspec(section ".data") extern const f32 lbl_4_rodata_130;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2B60;

s32 fn_4_3B60(s32 arg0, s32 arg1, void const * __restrict arg2, void * __restrict arg3, s32 * __restrict arg4) {
    void const *self = arg2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r8;
    s32 var_r9;
    void *temp_r4;
    void *temp_r4_2;

    var_r9 = 0;
    *arg4 = 0;
    if ((u32) lbl_4_bss_270 != 0U) {
        goto block_2;
    }
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    return -1;
block_2:
    if (arg1 != 0) {
        goto block_18;
    }
    M2C_FIELD(arg3, s32 *, 0) = 0;
    M2C_FIELD(arg3, s32 *, 8) = 0;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) == 2) {
        goto block_12;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) >= 2) {
        goto block_8;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) == 0) {
        goto block_10;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) >= 0) {
        goto block_11;
    }
    goto block_12;
block_8:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) >= 4) {
        goto block_12;
    }
    goto block_13;
block_10:
    *arg4 = 0;
    goto block_14;
block_11:
    var_r9 = 2;
    *arg4 = 3;
    goto block_14;
block_12:
    var_r9 = 1;
    *arg4 = 1;
    goto block_14;
block_13:
    var_r9 = 1;
    *arg4 = 2;
block_14:
    temp_r4 = (void *) (lbl_4_bss_270 + (var_r9 * 4));
    temp_r8 = lbl_4_bss_270 + M2C_FIELD(temp_r4, s32 *, 4);
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x34) >= arg0) {
        goto block_16;
    }
    M2C_FIELD(self, f32 *, 0) = (f32) lbl_4_rodata_130;
    M2C_FIELD(self, f32 *, 4) = (f32) lbl_4_rodata_130;
    M2C_FIELD(self, f32 *, 8) = (f32) lbl_4_rodata_130;
    M2C_FIELD(arg3, s32 *, 4) = 0;
    goto block_17;
block_16:
    temp_r0 = (s8) *((u8 *)&lbl_4_bss_274 + arg0) * 0x10;
    temp_r4_2 = (void *) (temp_r8 + temp_r0);
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(temp_r8 + temp_r0, M2C_UNK *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(temp_r4_2, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(temp_r4_2, f32 *, 8);
    temp_r0_2 = M2C_FIELD(temp_r4_2, s32 *, 0xC) << 0x10;
    temp_r0_3 = (s32) (MULT_HI(0x49F49F49, temp_r0_2) - temp_r0_2) >> 8;
    M2C_FIELD(arg3, s32 *, 4) = (s32) (temp_r0_3 + ((u32) temp_r0_3 >> 0x1FU));
block_17:
    return 0;
block_18:
    return fn_4_3CE0(self, arg3, arg4);
}
