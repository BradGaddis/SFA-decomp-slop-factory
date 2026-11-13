#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6F8;
extern f64 lbl_8038A710;
extern f32 lbl_8038A720;
extern const f32 lbl_8038A738;
extern const f32 lbl_8038A74C;
extern const f32 lbl_8038A758;
extern const f32 lbl_8038A7AC;

void fn_801203DC(u32 arg0, f32 farg0, f32 farg1) {
    s32 sp44;
    s32 sp40;
    M2C_UNK sp38;
    u32 sp34;
    u8 var_r4;
    u32 sp2C;
    u32 *sp28;
    M2C_UNK sp20;
    s32 sp1C;
    u32 spC;
    M2C_UNK sp10;
    s32 sp18;
    u32 *sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 temp_r0;
    s16 temp_r3_3;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 *temp_r3_4;
    u32 *temp_r4_2;
    u32 *temp_r5;
    u32 *temp_r5_2;
    u32 *temp_r5_3;
    u32 temp_r4;
    u8 temp_r0_2;
    u32 *sp30;
    u8 *temp_r31;

    temp_r31 = (unsigned char *) (arg0 + 0x40);
    temp_r5 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x118) != (u32) temp_r5) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x11C) == (u32) *temp_r5) {
        goto block_3;
    }
block_2:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_3:
    fn_8001FDE0((void *) arg0);
    temp_f2 = (f32) M2C_FIELD(arg0, s32 *, 0x100);
    M2C_FIELD(temp_r31, s32 *, 0x54) = (s32) -((temp_f2 * lbl_80385B08) - (f32) M2C_FIELD(temp_r31, s32 *, 0x54));
    temp_r4 = (u32) (u64) fn_8008C92C((u32) (temp_r31 + 0x40), arg0 + 0x130, arg0 + 0x148, arg0 + 0x120, arg0, 6U, 0U, lbl_80385B08, temp_f2, (f32) lbl_8038A710, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s8) M2C_FIELD(arg0, u8 *, 0x114) == 0) {
        goto block_6;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 < 0) {
        goto block_8;
    }
    fn_800679D4((u32) temp_r3, temp_r4, ((s32)0));
    goto block_8;
block_6:
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3_2 < 0) {
        goto block_41;
    }
    fn_80067A14((u32) temp_r3_2, temp_r4, ((s32)0));
    return;
block_8:
    if (!(((u8) M2C_FIELD(temp_r31, u8 *, 0x70) >> 7U) & 1)) {
        goto block_13;
    }
    temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x10);
    temp_r3_3 = M2C_FIELD(arg0, s16 *, 0xDE);
    temp_r0 = M2C_FIELD(temp_r4_2, s16 *, 0xDE);
    keep the source, add -opt nocse so temp_r3_3 is reloaded per chain {
        goto block_11;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = temp_r0;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(temp_r4_2, f32 *, 0xE8);
    goto block_19;
block_11:
    if (temp_r0 <= temp_r3_3) {
        goto block_19;
    }
    M2C_FIELD(temp_r4_2, s16 *, 0xDE) = temp_r3_3;
    M2C_FIELD(temp_r4_2, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    goto block_19;
block_13:
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) >= 0x1F4) {
        goto block_19;
    }
    temp_r3_4 = M2C_FIELD(arg0, u32 **, 0x10C);
    var_r4 = 0;
    if (temp_r3_4 == NULL) {
        goto block_17;
    }
    if ((u32) *temp_r3_4 != (u32) M2C_FIELD(arg0, u32 *, 0x110)) {
        goto block_17;
    }
    var_r4 = 1;
block_17:
    if (var_r4 != 0) {
        goto block_19;
    }
    fn_800D335C((u32) &sp38, arg0 + 0x10C, arg0, 0x39U, 0U, 0U, 0U, 1U, lbl_8038A7AC);
    sp30 = M2C_FIELD(arg0, u32 **, 0x10C);
    sp34 = M2C_FIELD(arg0, u32 *, 0x110);
    fn_800D2EF8(&sp30, (s32) temp_r31);
    temp_r5_2 = M2C_FIELD(arg0, u32 **, 0x10C);
    sp28 = temp_r5_2;
    sp2C = M2C_FIELD(arg0, u32 *, 0x110);
    fn_800D32DC(&sp28, 1, (s32) temp_r5_2, ((s32)0));
block_19:
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_41;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x115);
    if ((s8) temp_r0_2 == 1) {
        goto block_32;
    }
    if ((s8) temp_r0_2 >= 1) {
        goto block_24;
    }
    if ((s8) temp_r0_2 >= 0) {
        goto block_26;
    }
    goto block_40;
block_24:
    if ((s8) temp_r0_2 >= 3) {
        goto block_40;
    }
    goto block_34;
block_26:
    if (((u8) M2C_FIELD(temp_r31, u8 *, 0x70) >> 7U) & 1) {
        goto block_31;
    }
    fn_800D31D8(arg0 + 0x10C, 1, ((s32)0));
    sp40 = 0;
    sp44 = -1;
    fn_800D335C((u32) &sp20, (u32) &sp40, 0U, 0x1AU, (u32) (temp_r31 + 0x40), 0U, 0U, 1U, lbl_8038A738);
    sp18 = sp40;
    sp1C = sp44;
    fn_800D20C8(&sp18, 1);
    fn_800D335C((u32) &sp10, arg0 + 0x10C, arg0, 0x3AU, 0U, 0U, 0U, 1U, lbl_8038A74C);
    temp_r5_3 = M2C_FIELD(arg0, u32 **, 0x10C);
    sp8 = temp_r5_3;
    spC = M2C_FIELD(arg0, u32 *, 0x110);
    fn_800D32DC(&sp8, 1, (s32) temp_r5_3, ((s32)0));
block_31:
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_8038A6D8;
    M2C_FIELD(arg0, u8 *, 0x115) = (u8) (M2C_FIELD(arg0, u8 *, 0x115) + 1);
    return;
block_32:
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (temp_f2_2 + lbl_80385B08);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x104);
    if (!(temp_f1 > lbl_8038A6F8)) {
        goto block_41;
    }
    fn_800969D0(6U, (u32) (temp_r31 + 0x30), ((s32)0), ((s32)0), temp_f1, temp_f2_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_8038A6D8;
    M2C_FIELD(arg0, u8 *, 0x115) = (u8) (M2C_FIELD(arg0, u8 *, 0x115) + 1);
    return;
block_34:
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + lbl_80385B08);
    M2C_FIELD(temp_r31, f32 *, 0x44) = (f32) -((lbl_8038A758 * lbl_80385B08) - M2C_FIELD(temp_r31, f32 *, 0x44));
    if (!(((u8) M2C_FIELD(temp_r31, u8 *, 0x70) >> 7U) & 1)) {
        goto block_36;
    }
    M2C_FIELD(temp_r31, u32 *, 0x50) = fn_80031934(M2C_FIELD(temp_r31, u32 *, 0x50), 0U, 0xDCU, 0x10U);
block_36:
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) -((lbl_8038A6F8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x108));
    if (!(M2C_FIELD(arg0, f32 *, 0x108) < lbl_8038A6D8)) {
        goto block_38;
    }
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) lbl_8038A6D8;
block_38:
    if (!(M2C_FIELD(arg0, f32 *, 0x104) > lbl_8038A720)) {
        goto block_41;
    }
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_8038A6D8;
    M2C_FIELD(arg0, u8 *, 0x115) = (u8) (M2C_FIELD(arg0, u8 *, 0x115) + 1);
    return;
block_40:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_41:
    return;
}
