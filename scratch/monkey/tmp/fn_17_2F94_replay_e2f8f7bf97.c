#include "types.h"

__declspec(section ".data") extern s32 lbl_17_bss_264;
__declspec(section ".data") extern f32 lbl_17_rodata_138;
__declspec(section ".data") extern f32 lbl_17_rodata_13C;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_CC;
extern f32 lbl_80385B08;

void fn_17_2F94(void *arg0) {
    s32 temp_r7;
    u8 temp_r0;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r6;
    u8 temp_r6_2;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x20E);
    if (temp_r0 > 8U) {
        goto block_42;
    }
    switch (temp_r0);                               /* jump table: jumptable_17_data_324 */
case 0:
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) lbl_17_rodata_138;
    M2C_FIELD(arg0, u8 *, 0x20E) = 1U;
    return;
case 1:
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x210) != lbl_17_rodata_13C) {
        goto block_42;
    }
    M2C_FIELD(arg0, s8 *, 0x1FE) = 3;
    M2C_FIELD(arg0, u8 *, 0x20E) = 2U;
    return;
case 2:
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x210) != lbl_17_rodata_CC) {
        goto block_7;
    }
    M2C_FIELD(arg0, s8 *, 0x1FF) = 1;
block_7:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x210) != lbl_17_rodata_C0) {
        goto block_42;
    }
    M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
    return;
case 3:
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x177);
    if (temp_r6 < 6U) {
        goto block_11;
    }
    M2C_FIELD(arg0, s32 *, 0xC8) = 5;
    M2C_FIELD(arg0, u8 *, 0x20E) = 7U;
    return;
block_11:
    temp_r7 = (temp_r6 * 0x10) & 0xFF0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x214) < (s32) *(lbl_17_bss_264 + temp_r7)) {
        goto block_14;
    }
    if (!(M2C_FIELD((lbl_17_bss_264 + temp_r7), f32 *, 4) > lbl_17_rodata_C0)) {
        goto block_14;
    }
    M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(arg0, s32 *, 0xC8) = 1;
    M2C_FIELD(arg0, u8 *, 0x20E) = 4U;
    return;
block_14:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20F) != 0) {
        goto block_42;
    }
    if (temp_r6 >= 6U) {
        goto block_42;
    }
loop_17:
    temp_r6_2 = M2C_FIELD(arg0, u8 *, 0x20D);
    temp_r5 = *(lbl_17_bss_264 + ((M2C_FIELD(arg0, u8 *, 0x177) * 0x10) + temp_r6_2 + 8));
    M2C_FIELD(arg0, u8 *, 0x20D) = (u8) (temp_r6_2 + 1);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20D) < 8U) {
        goto block_19;
    }
    M2C_FIELD(arg0, u8 *, 0x20D) = 0U;
block_19:
    if ((s8) temp_r5 == 0) {
        goto loop_17;
    }
    if ((s8) temp_r5 == 2) {
        goto block_27;
    }
    if ((s8) temp_r5 >= 2) {
        goto block_24;
    }
    if ((s8) temp_r5 >= 1) {
        goto block_26;
    }
    return;
block_24:
    if ((s8) temp_r5 >= 4) {
        goto block_42;
    }
    goto block_29;
block_26:
    M2C_FIELD(arg0, s32 *, 0xC8) = 2;
    M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
    return;
block_27:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x177) == 5) {
        goto loop_17;
    }
    M2C_FIELD(arg0, s32 *, 0xC8) = 3;
    M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
    M2C_FIELD(arg0, u8 *, 0x20E) = 5U;
    return;
block_29:
    M2C_FIELD(arg0, s32 *, 0xC8) = 4;
    M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
    M2C_FIELD(arg0, u8 *, 0x20E) = 6U;
    return;
case 4:
    M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1EC) + lbl_80385B08);
    temp_r5_2 = M2C_FIELD(arg0, u8 *, 0x177);
    if (!(M2C_FIELD(arg0, f32 *, 0x1EC) > M2C_FIELD((lbl_17_bss_264 + ((temp_r5_2 * 0x10) & 0xFF0)), f32 *, 4))) {
        goto block_42;
    }
    if (temp_r5_2 != 5) {
        goto block_33;
    }
    M2C_FIELD(arg0, s32 *, 0xC8) = 3;
    M2C_FIELD(arg0, u8 *, 0x20F) = 1U;
    M2C_FIELD(arg0, u8 *, 0x20E) = 5U;
    return;
block_33:
    M2C_FIELD(arg0, u8 *, 0x20F) = 0U;
    M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
    return;
case 5:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20F) != 0) {
        goto block_42;
    }
    M2C_FIELD(arg0, s32 *, 0xC8) = 2;
    M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
    return;
case 6:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20F) != 0) {
        goto block_42;
    }
    M2C_FIELD(arg0, s32 *, 0xC8) = 2;
    M2C_FIELD(arg0, u8 *, 0x20E) = 3U;
    return;
case 7:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20C) == 0) {
        goto block_42;
    }
    M2C_FIELD(arg0, s32 *, 0xC8) = 6;
    M2C_FIELD(arg0, u8 *, 0x20E) = 8U;
    return;
block_42:
    return;
}