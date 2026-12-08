#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80388178;
extern const f32 lbl_8038819C;
extern const f32 lbl_803881A0;
extern const f32 lbl_803881A4;
extern const f32 lbl_803881A8;

u32 fn_80077634(u32 arg0) {
    u16 s0;
    s8 temp_r4_3;
    u32 *var_r4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r4;
    u8 temp_r4_2;
    void *__restrict temp_r3;
    u8 *temp_r5;
    u32 b0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1FF);
    if ((s8) temp_r0 == 1) {
        goto block_3;
    }
    if ((s8) temp_r0 == 2) {
        goto block_3;
    }
    M2C_FIELD(arg0, u8 *, 0x116) = 0U;
block_3:
    temp_r5 = (u8 *)&lbl_8022BB20 + 0x20;
    if (!(*(temp_r5 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)) & 0x10)) {
        goto block_7;
    }
    temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if ((s8) temp_r3_2 < 0xE) {
        goto block_6;
    }
    if ((s8) temp_r3_2 <= 0x10) {
        goto block_7;
    }
block_6:
    if ((s8) temp_r3_2 < 0x12) {
        goto block_10;
    }
block_7:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A0) != 0) {
        goto block_9;
    }
    M2C_FIELD(arg0, u8 *, 0x116) = 1U;
    M2C_FIELD(arg0, u8 *, 0x11A) = 0U;
    goto block_10;
block_9:
    M2C_FIELD(arg0, u8 *, 0x116) = 0U;
block_10:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A3) == 0) {
        goto block_17;
    }
    var_r4 = M2C_FIELD(arg0, u32 **, 0x38C);
    if ((var_r4 == 0)) {
        goto block_14;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0x390)) {
        goto block_53;
    }
    goto block_15;
block_14:
    var_r4 = NULL;
block_15:
    if (var_r4 != NULL) {
        goto block_53;
    }
    M2C_FIELD(arg0, u8 *, 0x3A3) = 0U;
    fn_80040EFC((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (s32) arg0);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x12) = 0;
    goto block_53;
block_17:
    temp_r3_3 = M2C_FIELD(arg0, u8 *, 0x3A0);
    if ((s8) temp_r3_3 == 2) {
        goto block_42;
    }
    if ((s8) temp_r3_3 >= 2) {
        goto block_53;
    }
    if ((s8) !temp_r3_3) {
        goto block_23;
    }
    if ((s8) temp_r3_3 >= 0) {
        goto block_30;
    }
    goto block_53;
block_23:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if ((s8) temp_r0_2 < 0x13) {
        goto block_26;
    }
    if ((s8) temp_r0_2 == 0x16) {
        goto block_53;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 3U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 3U;
    if (M2C_FIELD(arg0, u8 *, 0x3A0)) M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_26:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x116) == 0) {
        goto block_53;
    }
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x3A1);
    if ((s8) temp_r0_3 != 1) {
        goto block_29;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (u32) (s8) temp_r0_3, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = (u8) (s8) temp_r0_3;
    if (M2C_FIELD(arg0, u8 *, 0x3A0)) M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_80388178;
    goto block_53;
block_29:
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (u32) (s8) temp_r0_3, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = (u8) (s8) temp_r0_3;
    if (M2C_FIELD(arg0, u8 *, 0x3A0)) M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_30:
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if ((s8) temp_r0_4 < 0x13) {
        goto block_33;
    }
    if ((s8) temp_r0_4 == 0x16) {
        goto block_53;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 3U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 3U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_33:
    if ((s8) temp_r0_4 < 0xE) {
        goto block_36;
    }
    if ((s8) temp_r0_4 > 0x10) {
        goto block_36;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 2U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 2U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_36:
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x11A);
    if ((s8) temp_r4 <= 0) {
        goto block_38;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 2U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 2U;
    if (M2C_FIELD(arg0, u8 *, 0x3A0)) M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_38:
    if ((s8) temp_r4 >= 0) {
        goto block_40;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 2U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 2U;
    if (M2C_FIELD(arg0, u8 *, 0x3A0)) M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_40:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x116) == 0) {
        goto block_53;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 0U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_80388178;
    goto block_53;
block_42:
    temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if ((s8) temp_r0_5 < 0x13) {
        goto block_45;
    }
    if ((s8) temp_r0_5 == 0x16) {
        goto block_53;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 3U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 3U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    goto block_53;
block_45:
    temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x11A);
    if ((s8) temp_r4_2 <= 0) {
        goto block_47;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 1U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 1U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A4;
    goto block_53;
block_47:
    if ((s8) temp_r4_2 >= 0) {
        goto block_51;
    }
    if (!(*(temp_r5 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)) & 0x10)) {
        goto block_50;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0U, lbl_803881A8);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 0U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A4;
    goto block_53;
block_50:
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 1U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 1U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A4;
    goto block_53;
block_51:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x116) == 0) {
        goto block_14;
    }
    M2C_FIELD(arg0, u8 *, 0x3A1) = temp_r3_3;
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0U, lbl_8038819C);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 0U;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A4;
block_53:
    temp_r4_3 = (s8) M2C_FIELD(arg0, u8 *, 0x3A0) == 0;
    M2C_FIELD(arg0, s8 *, 0x3A2) = temp_r4_3;
    temp_r3 = (u8 *)&lbl_802A2B60 + ((M2C_FIELD(arg0, u8 *, 0x1FA) & 3) * 0x48);
    M2C_FIELD(temp_r3, s8 *, 0x11) = temp_r4_3;
    return (u32) temp_r3;
}
