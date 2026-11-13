#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80333AB8;
extern M2C_UNK lbl_80386B38;

    extern M2C_UNK fn_8014B5B8;
    extern M2C_UNK fn_8014B268;
    extern M2C_UNK fn_80149DA0;
    extern M2C_UNK fn_8014AB0C;
u32 fn_80191224(u32 arg0) {
    s32 temp_r0;
    u32 temp_ret;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_2;

    /* add `extern f32 fn_8018A20C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8018A20C((s32) (u8) arg0);
    temp_r3 = (void *) (temp_ret);
    fn_8018CE8C((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 8);
    if (temp_r0 == 2) {
        goto block_19;
    }
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_7;
    }
    if (temp_r0 >= 0) {
        goto block_13;
    }
    goto block_31;
block_5:
    if (temp_r0 >= 4) {
        goto block_31;
    }
    goto block_25;
block_7:
    M2C_FIELD(&lbl_80333AB8, s8 *, 0x13C) = 0;
    M2C_FIELD(&lbl_80333AB8, f32 *, 0x140) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
    M2C_FIELD(&lbl_80333AB8, f32 *, 0x144) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
    M2C_FIELD(&lbl_80333AB8, f32 *, 0x148) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
    M2C_FIELD(&lbl_80333AB8, f32 *, 0x14C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
    M2C_FIELD(&lbl_80333AB8, f32 *, 0x150) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) != 1) {
        goto block_9;
    }
    fn_80146830(0, 0);
    fn_80149CDC((u8 *)&lbl_80333AB8 + 0x154);
block_9:
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) == 0) {
        goto block_11;
    }
    fn_8014A9E0((u32) &lbl_80333AB8);
    fn_80146830((s32) fn_8014AB0C, (s32) &lbl_80333AB8);
    goto block_12;
block_11:
    fn_8014AA98((u32) &lbl_80333AB8);
block_12:
    M2C_FIELD(&lbl_80386B38, s32 *, 0) = 0;
    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_31;
block_13:
    temp_r3_2 = (u8 *)&lbl_80333AB8 + 0x154;
    M2C_FIELD(temp_r3_2, s8 *, 0x1C4) = 0;
    M2C_FIELD(temp_r3_2, f32 *, 0x1C8) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
    M2C_FIELD(temp_r3_2, f32 *, 0x1CC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
    M2C_FIELD(temp_r3_2, f32 *, 0x1D0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
    M2C_FIELD(temp_r3_2, f32 *, 0x1D4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
    M2C_FIELD(temp_r3_2, f32 *, 0x1D8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
    M2C_FIELD(temp_r3_2, f32 *, 0x1DC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) != 0) {
        goto block_15;
    }
    fn_80146830(0, 0);
    fn_8014AA4C(&lbl_80333AB8);
block_15:
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) == 1) {
        goto block_17;
    }
    fn_80149C6C((u32) ((u8 *)&lbl_80333AB8 + 0x154));
    fn_80146830((s32) fn_80149DA0, (s32) ((u8 *)&lbl_80333AB8 + 0x154));
    goto block_18;
block_17:
    fn_80149D28((u32) ((u8 *)&lbl_80333AB8 + 0x154));
block_18:
    M2C_FIELD(&lbl_80386B38, s32 *, 0) = 1;
    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_31;
block_19:
    temp_r4 = (u8 *)&lbl_80333AB8 + 0x334;
    M2C_FIELD(temp_r4, f32 *, 0x90) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
    M2C_FIELD(temp_r4, f32 *, 0x94) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
    M2C_FIELD(temp_r4, f32 *, 0x98) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) != 3) {
        goto block_21;
    }
    fn_8014683C(0, 0);
    fn_8014B108((u8 *)&lbl_80333AB8 + 0x334);
block_21:
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) == 2) {
        goto block_23;
    }
    fn_8014AEC0((u32) ((u8 *)&lbl_80333AB8 + 0x334));
    fn_8014683C((s32) fn_8014B268, (s32) ((u8 *)&lbl_80333AB8 + 0x334));
    goto block_24;
block_23:
    fn_8014B158((u32) ((u8 *)&lbl_80333AB8 + 0x334));
block_24:
    M2C_FIELD(&lbl_80386B38, s32 *, 4) = 2;
    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_31;
block_25:
    temp_r4_2 = (u8 *)&lbl_80333AB8 + 0x3D0;
    M2C_FIELD(temp_r4_2, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
    M2C_FIELD(temp_r4_2, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
    M2C_FIELD(temp_r4_2, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
    M2C_FIELD(temp_r4_2, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
    M2C_FIELD(temp_r4_2, f32 *, 0x4C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
    M2C_FIELD(temp_r4_2, f32 *, 0x50) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
    M2C_FIELD(temp_r4_2, s32 *, 0x54) = (s32) M2C_FIELD(temp_r3, s32 *, 0x24);
    M2C_FIELD(temp_r4_2, s32 *, 0x58) = (s32) M2C_FIELD(temp_r3, s32 *, 0x28);
    M2C_FIELD(temp_r4_2, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C);
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) != 2) {
        goto block_27;
    }
    fn_8014683C(0, 0);
    fn_8014BA98((u8 *)&lbl_80333AB8 + 0x3D0);
block_27:
    if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) == 3) {
        goto block_29;
    }
    fn_8014BA50((u8 *)&lbl_80333AB8 + 0x3D0);
    fn_8014683C((s32) fn_8014B5B8, (s32) ((u8 *)&lbl_80333AB8 + 0x3D0));
    goto block_30;
block_29:
    fn_8014B788((u32) ((u8 *)&lbl_80333AB8 + 0x3D0));
block_30:
    M2C_FIELD(&lbl_80386B38, s32 *, 4) = 3;
    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_31:
    return 0U;
}
