#include "types.h"

typedef struct {
    f32 x, y;
    u16 z;
    u16 pad;
} S;

extern S lbl_13_data_160[];
extern const f32 lbl_13_rodata_724[];

s32 fn_13_6A1C(s32 unused, u8 *arg) {
    s32 i = (*(s16 *) (arg + 2)) & 3;

    lbl_13_data_160[i].x = (f32) (*(s16 *) (arg + 0x14)) / ((f32 *) lbl_13_rodata_724)[0];
    lbl_13_data_160[i].y = (f32) (*(s16 *) (arg + 0x16)) / ((f32 *) lbl_13_rodata_724)[0];
    lbl_13_data_160[i].z = (u16) (s32) (f32) (*(s16 *) (arg + 0x18));
    return 0;
}

__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;

s32 fn_13_6AC4(void *arg0, void const *arg1, u8 *arg2) {
    u16 temp_r9;
    u32 *var_r31;
    u32 var_r3;
    u32 temp_r7;

    var_r31 = M2C_FIELD(arg0, u32 **, 0xE0);
    if (var_r31 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r31 == (u32) M2C_FIELD(arg0, u32 *, 0xE4)) {
        goto block_4;
    }
block_3:
    var_r31 = NULL;
block_4:
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) < 0x27U) {
        goto block_6;
    }
    return 0;
block_6:
    fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
    M2C_FIELD(arg2, u8 *, 0x20) = 0x1EU;
    if (var_r31 == NULL) {
        goto block_11;
    }
    var_r3 = fn_8001EEC0((u32) arg1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xEC) == 8) {
        goto block_9;
    }
    var_r3 = (u32) ((s32) ((var_r3 >> 0x1FU) + var_r3) >> 1);
block_9:
    if ((s16) M2C_FIELD(var_r31, s16 *, 0x188) >= (s32) var_r3) {
        goto block_11;
    }
    M2C_FIELD(var_r31, s16 *, 0x188) = (s16) var_r3;
    M2C_FIELD(var_r31, s32 *, 0x18C) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(var_r31, s32 *, 0x190) = (s32) M2C_FIELD(arg1, s32 *, 4);
    M2C_FIELD(var_r31, s32 *, 0x194) = (s32) M2C_FIELD(arg1, s32 *, 8);
    M2C_FIELD(var_r31, s32 *, 0x198) = (s32) M2C_FIELD(arg1, s32 *, 0xC);
    M2C_FIELD(var_r31, s32 *, 0x19C) = (s32) M2C_FIELD(arg1, s32 *, 0x10);
    M2C_FIELD(var_r31, s32 *, 0x1A0) = (s32) M2C_FIELD(arg1, s32 *, 0x14);
    M2C_FIELD(var_r31, s32 *, 0x1A4) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
    M2C_FIELD(var_r31, s32 *, 0x1A8) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
    M2C_FIELD(var_r31, s32 *, 0x1AC) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    temp_r9 = M2C_FIELD(arg1, u16 *, 0x28);
    M2C_FIELD(var_r31, s32 *, 0x1B0) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(var_r31, u16 *, 0x1B4) = temp_r9;
    M2C_FIELD(var_r31, u8 *, 0x1B6) = (u8) M2C_FIELD(arg1, u8 *, 0x2A);
    M2C_FIELD(var_r31, s32 *, 0x1B8) = (s32) M2C_FIELD(arg2, s32 *, 0);
    M2C_FIELD(var_r31, f32 *, 0x1BC) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(var_r31, s32 *, 0x1C0) = (s32) M2C_FIELD(arg2, s32 *, 8);
    M2C_FIELD(var_r31, s32 *, 0x1C4) = (s32) M2C_FIELD(arg2, s32 *, 0xC);
    M2C_FIELD(var_r31, s32 *, 0x1C8) = (s32) M2C_FIELD(arg2, s32 *, 0x10);
    temp_r7 = M2C_FIELD(arg2, u32 *, 0x14);
    M2C_FIELD(var_r31, u32 *, 0x1CC) = temp_r7;
    M2C_FIELD(var_r31, s32 *, 0x1D0) = (s32) M2C_FIELD(arg2, s32 *, 0x18);
    M2C_FIELD(var_r31, s32 *, 0x1D4) = (s32) M2C_FIELD(arg2, s32 *, 0x1C);
    M2C_FIELD(var_r31, u8 *, 0x1D8) = (u8) M2C_FIELD(arg2, u8 *, 0x20);
    fn_8009145C(0x36U, (u32) (arg2 + 8), 0U, 0U, temp_r7, (u32) &lbl_13_rodata_6BC, (u32) temp_r9, lbl_13_rodata_6BC, lbl_13_rodata_6A0);
block_11:
    return 0;
}
