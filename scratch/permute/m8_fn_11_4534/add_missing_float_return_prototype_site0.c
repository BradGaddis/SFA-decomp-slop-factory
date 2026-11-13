#include "types.h"

extern void fn_11_41E4();
extern void fn_11_4210();
extern void fn_11_426C();
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_528;
__declspec(section ".data") extern f32 lbl_11_rodata_61C;
__declspec(section ".data") extern f32 lbl_11_rodata_630;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;

u32 fn_11_4534(s32 arg0, void *arg1, s32 arg2) {
    M2C_UNK sp8;
    f32 temp_f1;
    f32 var_f1;
    s32 temp_r31;
    s32 var_r31;
    u32 temp_r3;
    u32 temp_ret;
    void *temp_r4;
    void *temp_r5;

    var_r31 = arg2;
    if (var_r31 < 0) {
        goto block_2;
    }
    if ((u32) var_r31 < 0x1AU) {
        goto block_3;
    }
block_2:
    return 0U;
block_3:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 1) {
        goto block_5;
    }
    var_r31 += 0xE;
block_5:
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x110);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_14;
    }
    fn_8002010C(temp_r3, 2U, M2C_BITS_F32(temp_ret), ((s32)0));
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_426C);
    temp_r31 = var_r31 * 8;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_11_41E4);
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(((u8 *)&lbl_11_rodata_528 + temp_r31), u16 *, 2), temp_r3, 0U, temp_r3 + 0x40, 0x21FFU);
    temp_r5 = (u8 *)&lbl_11_rodata_528 + temp_r31;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) *((u8 *)&lbl_11_rodata_528 + temp_r31);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xA00);
    if (!(M2C_FIELD(temp_r5, u16 *, 4) & 1)) {
        goto block_8;
    }
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_4210);
block_8:
    temp_r4 = M2C_FIELD(arg1, void **, 0);
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 4);
    if (temp_r4 == NULL) {
        goto block_10;
    }
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
block_10:
    M2C_FIELD(temp_r3, s32 *, 0xFC) = (s32) M2C_FIELD(arg1, s32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) lbl_11_rodata_630;
    var_f1 = M2C_FIELD(temp_r3, f32 *, 0x84);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) (var_f1 + M2C_FIELD(temp_r3, f32 *, 0xE0));
    if (!(M2C_FIELD(temp_r5, u16 *, 4) & 8)) {
        goto block_12;
    }
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (u16) (M2C_FIELD(temp_r3, s32 *, 0x94) - 0x4000);
    extern f32 fn_8015F068(s32);  /* declare once at file scope; the implicit int return forces an int->float conversion */

    M2C_FIELD(...) = (f32) ((lbl_11_rodata_61C * fn_8015F068(M2C_FIELD(temp_r3, s32 *, 0x94))) + M2C_FIELD(temp_r3, f32 *, 0x80));
    var_f1 = fn_8015EFD0(M2C_FIELD(temp_r3, s32 *, 0x94));
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) ((lbl_11_rodata_61C * var_f1) + M2C_FIELD(temp_r3, f32 *, 0x88));
block_12:
    M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) M2C_FIELD(((u8 *)&lbl_11_rodata_528 + temp_r31), s16 *, 6);
    temp_f1 = M2C_BITS_F32(fn_80066520(temp_r3 + 0x80, (u32) &sp8, temp_r3, 0xCU, var_f1)) + M2C_FIELD(temp_r3, f32 *, 0xE0);
    if (!(temp_f1 > M2C_FIELD(temp_r3, f32 *, 0x84))) {
        goto block_14;
    }
    M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f1;
block_14:
    return temp_r3;
}
