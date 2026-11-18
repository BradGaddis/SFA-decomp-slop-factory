#include "types.h"
extern u32 fn_8014B5B8();
extern u32 fn_8014B268();
extern u32 sp10;
extern u32 fn_80149DA0();
extern u32 fn_8014AB0C();
extern u32 sp58;
extern u32 saved_reg_lr;

__declspec(section ".data") extern M2C_UNK lbl_80333AB8;
extern M2C_UNK lbl_80386B38;

s32 fn_80190FE0(void) {
    M2C_UNK sp50;
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    void *__restrict temp_r3_3;
    void *__restrict temp_r3_4;
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;
    void *__restrict temp_r4_3;

    temp_r3_2 = fn_8018A130(1U, (u32) &sp50);
    if (temp_r3_2 < 0) {
        return temp_r3_2;
    }
    temp_r3_3 = (void *)(fn_8018A20C((s32) sp58));
    temp_r0 = M2C_FIELD(temp_r3_3, s32 *, 8);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        M2C_FIELD(&lbl_80333AB8, s8 *, 0x13C) = 0;
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x140) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0xC);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x144) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x10);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x148) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x14);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x14C) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x18);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x150) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x1C);
        fn_8014A9E0((u32) &lbl_80333AB8);
        fn_80146830((s32) fn_8014AB0C, (s32) &lbl_80333AB8);
        M2C_FIELD(&lbl_80386B38, s32 *, 0) = 0;
        break;
    case 1:                                         /* switch 1 */
        temp_r4 = (u8 *)&lbl_80333AB8 + 0x154;
        M2C_FIELD(temp_r4, s8 *, 0x1C4) = 0;
        M2C_FIELD(temp_r4, f32 *, 0x1C8) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0xC);
        M2C_FIELD(temp_r4, f32 *, 0x1CC) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x10);
        M2C_FIELD(temp_r4, f32 *, 0x1D0) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x14);
        M2C_FIELD(temp_r4, f32 *, 0x1D4) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x18);
        M2C_FIELD(temp_r4, f32 *, 0x1D8) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x1C);
        M2C_FIELD(temp_r4, f32 *, 0x1DC) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0x20);
        fn_80149C6C((u32) temp_r4);
        fn_80146830((s32) fn_80149DA0, (s32) ((u8 *)&lbl_80333AB8 + 0x154));
        M2C_FIELD(&lbl_80386B38, s32 *, 0) = 1;
        break;
    default:                                        /* switch 1 */
        fn_80146830(0, 0);
        M2C_FIELD(&lbl_80386B38, s32 *, 0) = -1;
        break;
    }
    /* add `extern f32 fn_8018A130(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8018A130(2U, (u32) &sp8);
    if (temp_r3 < 0) {
        return temp_r3;
    }
    temp_r3_4 = (void *)(fn_8018A20C((s32) sp10));
    temp_r0_2 = M2C_FIELD(temp_r3_4, s32 *, 8);
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 2:                                         /* switch 2 */
        temp_r4_2 = (u8 *)&lbl_80333AB8 + 0x334;
        M2C_FIELD(temp_r4_2, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0xC);
        M2C_FIELD(temp_r4_2, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x10);
        M2C_FIELD(temp_r4_2, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x14);
        fn_8014AEC0((u32) temp_r4_2);
        fn_8014683C((s32) fn_8014B268, (s32) ((u8 *)&lbl_80333AB8 + 0x334));
        M2C_FIELD(&lbl_80386B38, s32 *, 4) = 2;
        break;
    case 3:                                         /* switch 2 */
        temp_r4_3 = (u8 *)&lbl_80333AB8 + 0x3D0;
        M2C_FIELD(temp_r4_3, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0xC);
        M2C_FIELD(temp_r4_3, s32 *, 0x40) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x10);
        M2C_FIELD(temp_r4_3, s32 *, 0x44) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x14);
        M2C_FIELD(temp_r4_3, s32 *, 0x48) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x18);
        M2C_FIELD(temp_r4_3, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x1C);
        M2C_FIELD(temp_r4_3, s32 *, 0x50) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x20);
        M2C_FIELD(temp_r4_3, s32 *, 0x54) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x24);
        M2C_FIELD(temp_r4_3, s32 *, 0x58) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x28);
        M2C_FIELD(temp_r4_3, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r3_4, s32 *, 0x2C);
        fn_8014BA50(temp_r4_3);
        fn_8014683C((s32) fn_8014B5B8, (s32) ((u8 *)&lbl_80333AB8 + 0x3D0));
        M2C_FIELD(&lbl_80386B38, s32 *, 4) = 3;
        break;
    default:                                        /* switch 2 */
        fn_8014683C(0, 0);
        M2C_FIELD(&lbl_80386B38, s32 *, 4) = -1;
        break;
    }
    return 0;
}
