#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;

u32 fn_80067098(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1) {
    f32 sp10;
    f64 sp8;
    s16 temp_r0;
    s16 temp_r3_2;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r7;
    void *temp_r8;
    void *temp_r9;

    u8 *unkspC;
    if ((s32) arg0 < 0) {
        goto block_3;
    }
    if ((s32) arg0 >= 0x200) {
        goto block_3;
    }
    temp_r3 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (arg0 * 0x24);
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0) != 0U) {
        goto block_4;
    }
block_3:
    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_80387DA4;
    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80387DA0;
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_80387DA4;
    return -1U;
block_4:
    temp_r0 = M2C_FIELD(temp_r3, s16 *, 0x18);
    temp_r9 = M2C_FIELD(temp_r3, void **, 8);
    temp_r8 = M2C_FIELD(temp_r3, void **, 4);
    if (temp_r0 < 0) {
        goto block_18;
    }
    if (temp_r0 >= 0x2D0) {
        goto block_18;
    }
    temp_r7 = (void *) (*((u8 *)&lbl_802B2CD0 + 0x260 + (temp_r0 * 4)));
    if (temp_r7 == NULL) {
        goto block_18;
    }
    if ((s32) arg1 < 0) {
        goto block_18;
    }
    if ((s32) arg1 >= (s16) M2C_FIELD(temp_r7, s16 *, 0x20)) {
        goto block_18;
    }
    M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0x59A0), s32 *, 0x14) = (s32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_r3_2 = (short) (*(M2C_FIELD(temp_r7, u8 ***, 0x50) + (arg1 * 0x10)));
    temp_r4 = M2C_FIELD(temp_r7, s32 *, 0x58);
    if (temp_r3_2 <= 0) {
        goto block_11;
    }
    temp_r3_3 = (void *) (temp_r4 + ((temp_r3_2 - 1) * 6));
    sp8 = M2C_FIELD(temp_r3_3, f64 *, 0);
    sp10 = (f32) M2C_FIELD(temp_r3_3, f64 *, 4);
    goto block_12;
block_11:
    temp_r3_4 = (void *) (temp_r4 - ((temp_r3_2 + 1) * 6));
    sp8 = (f64) -M2C_FIELD(temp_r3_4, f64 *, 0);
    sp10 = -M2C_FIELD(temp_r3_4, f64 *, 4);
block_12:
    ((s32)0);
    if (temp_r8 == NULL) {
        goto block_14;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) ((sp10 * M2C_FIELD((u32) temp_r8, f32 *, 0x18)) + (((f32) sp8 * M2C_FIELD((u32) temp_r8, f32 *, 0)) + ((u32) unkspC * M2C_FIELD(temp_r8, f32 *, 0xC))));
    M2C_FIELD(arg2, f32 *, 4) = (f32) ((sp10 * M2C_FIELD((u32) temp_r8, f32 *, 0x1C)) + (((f32) sp8 * M2C_FIELD((u32) temp_r8, f32 *, 4)) + ((u32) unkspC * M2C_FIELD(temp_r8, f32 *, 0x10))));
    M2C_FIELD(arg2, f32 *, 8) = (f32) ((sp10 * M2C_FIELD((u32) temp_r8, f32 *, 0x20)) + (((f32) sp8 * M2C_FIELD((u32) temp_r8, f32 *, 8)) + ((u32) unkspC * M2C_FIELD(temp_r8, f32 *, 0x14))));
    goto block_17;
block_14:
    if (temp_r9 == NULL) {
        goto block_16;
    }
    M2C_FIELD(arg2, f32 *, 0) = (f32) ((sp10 * M2C_FIELD((u32) temp_r9, f32 *, 0x20)) + (((f32) sp8 * M2C_FIELD((u32) temp_r9, f32 *, 0)) + ((u32) unkspC * M2C_FIELD(temp_r9, f32 *, 0x10))));
    M2C_FIELD(arg2, f32 *, 4) = (f32) ((sp10 * M2C_FIELD((u32) temp_r9, f32 *, 0x24)) + (((f32) sp8 * M2C_FIELD((u32) temp_r9, f32 *, 4)) + ((u32) unkspC * M2C_FIELD(temp_r9, f32 *, 0x14))));
    M2C_FIELD(arg2, f32 *, 8) = (f32) ((sp10 * M2C_FIELD((u32) temp_r9, f32 *, 0x28)) + (((f32) sp8 * M2C_FIELD((u32) temp_r9, f32 *, 8)) + ((u32) unkspC * M2C_FIELD(temp_r9, f32 *, 0x18))));
    goto block_17;
block_16:
    M2C_FIELD(arg2, f32 *, 0) = (f32) sp8;
    M2C_FIELD(arg2, f32 *, 4) = (float)(u32) (unkspC);
    M2C_FIELD(arg2, f32 *, 8) = sp10;
block_17:
    return 0U;
block_18:
    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_80387DA4;
    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80387DA0;
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_80387DA4;
    return -1U;
}
