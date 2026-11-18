#include "types.h"






extern "C" M2C_UNK CARDClose(M2C_UNK);

extern "C" M2C_UNK CARDDeleteAsync(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK CARDCheckAsync(M2C_UNK, M2C_UNK);

extern "C" M2C_UNK CARDMountAsync(M2C_UNK, void *, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012CB64(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012CDF8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012D110(M2C_UNK);
extern "C" M2C_UNK fn_8014FA7C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801531A4(M2C_UNK);
extern "C" M2C_UNK fn_80153EA8(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A92C;

    extern M2C_UNK jumptable_802621B0;
extern "C" void fn_80127F48(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_4;
    u32 temp_r0_3;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 > 0x1AU) {
        goto block_65;
    }
    switch (temp_r0) {  /* jump table: jumptable_802621B0 */
case 0:
    fn_8012D110((s32) arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_83;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
    return;
case 2:
    if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, void **, 0x108), 0, 0) == -1) {
        goto block_83;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    return;
case 3:
    fn_8012CDF8(arg0, 6U);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_83;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
    return;
case 6:
    if (CARDCheckAsync(M2C_FIELD(arg0, s32 *, 0x6C), 0) == -1) {
        goto block_83;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 7U;
    return;
case 7:
    fn_8012CB64((s32) arg0, 9);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_83;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
    return;
case 9:
    temp_r3 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
    if (temp_r3 != 0) {
        goto block_14;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x17U;
    return;
block_14:
    if (temp_r3 != -4) {
        goto block_83;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
case 23:
    CARDDeleteAsync(M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, 0);
    M2C_FIELD(arg0, s32 *, 0x74) = 0x13;
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, u32 *, 0x34) = 0x18U;
    return;
case 24:
    /* add `extern f32 fn_8014FA7C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_802621B0);
    if (temp_r3_2 == -4) {
        goto block_32;
    }
    if (!(temp_r3_2 < -4)) {
        goto block_25;
    }
    if (temp_r3_2 == -0xA) {
        goto block_47;
    }
    if (!(temp_r3_2 < -0xA)) {
        goto block_23;
    }
    if (temp_r3_2 == -0x80) {
        goto block_47;
    }
    goto block_47;
block_23:
    if (!(temp_r3_2 < -5)) {
        goto block_33;
    }
    goto block_47;
block_25:
    if (temp_r3_2 == -1) {
        goto block_31;
    }
    if (!(temp_r3_2 < -1)) {
        goto block_29;
    }
    if (!(temp_r3_2 < -2)) {
        goto block_47;
    }
    goto block_33;
block_29:
    if (temp_r3_2 >= 1) {
        goto block_47;
    }
    goto block_32;
block_31:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x13;
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    return;
block_32:
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
    return;
block_33:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_2 >= 0xA) {
        goto block_38;
    }
    if ((s32) temp_r0_2 == 1) {
        goto block_83;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_43;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_42;
    }
    return;
block_38:
    if ((s32) temp_r0_2 == 0x1A) {
        goto block_46;
    }
    if ((s32) temp_r0_2 >= 0x1A) {
        goto block_83;
    }
    if ((s32) temp_r0_2 >= 0x19) {
        goto block_45;
    }
    goto block_44;
block_42:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_43:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_44:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_45:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_46:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_47:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x15;
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_3 >= 0xA) {
        goto block_52;
    }
    if ((s32) temp_r0_3 == 1) {
        goto block_83;
    }
    if ((s32) temp_r0_3 >= 1) {
        goto block_57;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_56;
    }
    return;
block_52:
    if ((s32) temp_r0_3 == 0x1A) {
        goto block_60;
    }
    if ((s32) temp_r0_3 >= 0x1A) {
        goto block_83;
    }
    if ((s32) temp_r0_3 >= 0x19) {
        goto block_59;
    }
    goto block_58;
block_56:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_57:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_58:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_59:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_60:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 25:
    if (CARDClose(arg0 + 0x88) == -1) {
        goto block_83;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
case 26:
    if (fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C)) == -1) {
        goto block_83;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
    return;
case 1:
case 4:
case 5:
case 8:
case 10:
case 11:
case 12:
case 13:
case 14:
case 15:
case 16:
case 17:
case 18:
case 19:
case 20:
case 21:
case 22:
block_65:
    if (!(M2C_FIELD(arg0, s32 *, 0x10C) & 2)) {
        goto block_82;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0x14;
    temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_4 >= 0xA) {
        goto block_71;
    }
    if ((s32) temp_r0_4 == 1) {
        goto block_80;
    }
    if ((s32) temp_r0_4 >= 1) {
        goto block_76;
    }
    if ((s32) temp_r0_4 >= 0) {
        goto block_75;
    }
    goto block_80;
block_71:
    if ((s32) temp_r0_4 == 0x1A) {
        goto block_79;
    }
    if ((s32) temp_r0_4 >= 0x1A) {
        goto block_80;
    }
    if ((s32) temp_r0_4 >= 0x19) {
        goto block_78;
    }
    goto block_77;
block_75:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_80;
block_76:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_80;
block_77:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_80;
block_78:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_80;
block_79:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_80:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x110) != lbl_8038A92C) {
        goto block_83;
    }
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_82:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_83:
    return;
    }
}
