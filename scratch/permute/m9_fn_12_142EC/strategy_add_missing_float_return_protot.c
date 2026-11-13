#include "types.h"

extern void fn_12_14558();
extern void fn_12_1455C();
extern void fn_12_149C4();
__declspec(section ".data") extern M2C_UNK lbl_12_data_538;
__declspec(section ".data") extern const f32 lbl_12_rodata_87C;
__declspec(section ".data") extern f32 lbl_12_rodata_888;
__declspec(section ".data") extern f32 lbl_12_rodata_88C;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_801239BC;
u32 fn_12_142EC(s32 arg0, void *arg1, void *arg2, void *arg3, s8 arg4, s8 arg5, s32 arg6, f32 farg0) {
    s32 temp_r26;
    s32 var_r3;
    u8 temp_r28;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r6;
    u32 temp_ret;
    void *temp_r3_2;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x1D0);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_7;
    }
  temp_r6 = (u32) arg4 >> 0x1FU;
   temp_r0 = (arg4 << 0x1D) - temp_r6;
    temp_r28 = ((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r6;
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x100;
    if (arg5 != 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
    goto block_4;
block_3:
    M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = NULL;
block_4:
    M2C_FIELD(temp_r3, s32 *, 0x34) = (s32) arg5;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_1455C);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_149C4);
    temp_r26 = temp_r28 * 2;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_14558);
    M2C_FIELD(temp_r3, s16 *, 0x100) = 0x9000;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) *((u8 *)&lbl_12_data_538 + 8 + (temp_r28 * 4));
    fn_8001F4C0((void *) temp_r3, (s32) (u16) *((u8 *)&lbl_12_data_538 + 0x28 + temp_r26));
    M2C_FIELD(temp_r3, u16 *, 0xE4) = (u16) *((u8 *)&lbl_12_data_538 + 0x58 + temp_r26);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg2, s32 *, 0);
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg2, s32 *, 4);
    M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg2, s32 *, 8);
    M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x90) + fn_80015AB8(2));
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x94) + fn_80015AB8(2));
    M2C_FIELD(temp_r3, s32 *, 0x1C4) = arg0;
    M2C_FIELD(temp_r3, u8 ***, 0x1C8) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
    M2C_FIELD(temp_r3, s32 *, 0x17C) = arg6;
    M2C_FIELD(temp_r3, s8 *, 0x180) = temp_r28;
    var_r3 = ((fn_80015AB8(2) & 0x7FFF) % 5) - 3;
    if (var_r3 < 0) {
        goto block_6;
    }
    var_r3 += 1;
block_6:
    temp_r3_2 = (void *) (temp_r3 + 0x160);
    M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) (lbl_12_rodata_888 * (lbl_12_rodata_88C * (f32) var_r3));
    M2C_FIELD(temp_r3, s32 *, 0x174) = -1;
    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_12_rodata_87C;
    M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) M2C_FIELD(arg3, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) M2C_FIELD(arg3, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) M2C_FIELD(arg3, f32 *, 8);
    fn_8015E904(temp_r3_2, temp_r3_2);
    M2C_FIELD(temp_r3, f32 *, 0x16C) = farg0;
block_7:
    return temp_r3;
}
