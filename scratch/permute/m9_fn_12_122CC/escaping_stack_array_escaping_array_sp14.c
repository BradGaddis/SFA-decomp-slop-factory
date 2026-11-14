#include "types.h"

__declspec(section ".data") extern s32 lbl_12_rodata_7A8;
__declspec(section ".data") extern s32 lbl_12_rodata_7AC;
__declspec(section ".data") extern s32 lbl_12_rodata_7B0;
__declspec(section ".data") extern s32 lbl_12_rodata_7B4;
__declspec(section ".data") extern const f32 lbl_12_rodata_7E0;
__declspec(section ".data") extern f32 lbl_12_rodata_7E4;
__declspec(section ".data") extern f32 lbl_12_rodata_7FC;
__declspec(section ".data") extern f32 lbl_12_rodata_804;
__declspec(section ".data") extern f32 lbl_12_rodata_824;

void fn_12_122CC(u8 *arg0) {
    u32 sp54;
    M2C_UNK sp58;
    u32 b0;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    M2C_UNK sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    M2C_UNK sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14Arr[4];rr[2];
    s32 sp14Arr[3];
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *var_r5;
    u32 *var_r5_2;
    u32 *var_r5_3;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 var_r4_6;
    void *temp_r11;
    void *temp_r30;
    void *temp_r30_2;
    void *temp_r30_3;

    temp_r11 = M2C_FIELD(arg0, void **, 0x10);
    sp14Arr[0] = lbl_12_rodata_7A8;
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(temp_r11, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) M2C_FIELD(temp_r11, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(temp_r11, f32 *, 0x88);
    fn_800D335C((u32) &sp58, arg0 + 0x154, (u32) arg0, 0x2A0U, 0U, 0U, 0U, 1U, lbl_12_rodata_7E0);
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x154);
    var_r4 = 0;
    if (temp_r3 == NULL) {
        goto block_3;
    }
    if ((u32) *temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0x158)) {
        goto block_3;
    }
    var_r4 = 1;
block_3:
    if (var_r4 == 0) {
        goto block_11;
    }
    sp50 = M2C_FIELD(arg0, u32 **, 0x154);
    sp54 = M2C_FIELD(arg0, u32 *, 0x158);
    fn_800D32DC(&sp50, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    sp14Arr[1] = lbl_12_rodata_7AC;
    sp48 = M2C_FIELD(arg0, u32 **, 0x154);
    sp4C = M2C_FIELD(arg0, u32 *, 0x158);
    fn_800D1834(&sp48, &sp14Arr[1], -1);
    var_r5 = M2C_FIELD(arg0, u32 **, 0x154);
    var_r4_2 = 0;
    if (var_r5 == NULL) {
        goto block_7;
    }
    if ((u32) *var_r5 != (u32) M2C_FIELD(arg0, u32 *, 0x158)) {
        goto block_7;
    }
    var_r4_2 = 1;
block_7:
    if (var_r4_2 == 0) {
        goto block_9;
    }
    goto block_10;
block_9:
    var_r5 = NULL;
block_10:
    temp_r30 = M2C_FIELD(var_r5, void **, 0x1D8);
    fn_800EFBD0(temp_r30, 0, (s32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800EFA48(temp_r30, 1, (s32) &sp14Arr[0], (s32) (arg0 + 0x16C));
    fn_800EF830((u32) temp_r30, lbl_12_rodata_7E0, lbl_12_rodata_824);
    fn_800EF7EC(temp_r30, 0, (s32) &lbl_12_rodata_7E4, M2C_ERROR(/* Read from unset register $r6 */));
block_11:
    fn_800D335C((u32) &sp40, (u32) (arg0 + 0x15C), (u32) arg0, 0x2A0U, 0U, 0U, 0U, 1U, lbl_12_rodata_7E0);
    temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x15C);
    var_r4_3 = 0;
    if (temp_r3_2 == NULL) {
        goto block_14;
    }
    if ((u32) *temp_r3_2 != (u32) M2C_FIELD(arg0, u32 *, 0x160)) {
        goto block_14;
    }
    var_r4_3 = 1;
block_14:
    if (var_r4_3 == 0) {
        goto block_22;
    }
    sp38 = M2C_FIELD(arg0, u32 **, 0x15C);
    sp3C = M2C_FIELD(arg0, u32 *, 0x160);
    fn_800D32DC(&sp38, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    sp14Arr[2] = lbl_12_rodata_7B0;
    sp30 = M2C_FIELD(arg0, u32 **, 0x15C);
    sp34 = M2C_FIELD(arg0, u32 *, 0x160);
    fn_800D1834(&sp30, &sp14Arr[2], -1);
    var_r5_2 = M2C_FIELD(arg0, u32 **, 0x15C);
    var_r4_4 = 0;
    if (var_r5_2 == NULL) {
        goto block_18;
    }
    if ((u32) *var_r5_2 != (u32) M2C_FIELD(arg0, u32 *, 0x160)) {
        goto block_18;
    }
    var_r4_4 = 1;
block_18:
    if (var_r4_4 == 0) {
        goto block_20;
    }
    goto block_21;
block_20:
    var_r5_2 = NULL;
block_21:
    temp_r30_2 = M2C_FIELD(var_r5_2, void **, 0x1D8);
    fn_800EFBD0(temp_r30_2, 0, (s32) var_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800EFA48(temp_r30_2, 1, (s32) &sp14Arr[0], (s32) (arg0 + 0x16C));
    fn_800EF830((u32) temp_r30_2, lbl_12_rodata_804, lbl_12_rodata_7FC);
block_22:
    fn_800D335C((u32) &sp28, (u32) (arg0 + 0x164), (u32) arg0, 0x2A0U, 0U, 0U, 0U, 1U, lbl_12_rodata_7E0);
    temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x164);
    var_r4_5 = 0;
    if (temp_r3_3 == NULL) {
        goto block_25;
    }
    if ((u32) *temp_r3_3 != (u32) M2C_FIELD(arg0, u32 *, 0x168)) {
        goto block_25;
    }
    var_r4_5 = 1;
block_25:
    if (var_r4_5 == 0) {
        goto block_33;
    }
    sp20 = M2C_FIELD(arg0, u32 **, 0x164);
    sp24 = M2C_FIELD(arg0, u32 *, 0x168);
    fn_800D32DC(&sp20, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    sp14Arr[3] = lbl_12_rodata_7B4;
    sp18 = M2C_FIELD(arg0, u32 **, 0x164);
    sp1C = M2C_FIELD(arg0, u32 *, 0x168);
    fn_800D1834(&sp18, &sp14Arr[3], -1);
    var_r5_3 = M2C_FIELD(arg0, u32 **, 0x164);
    var_r4_6 = 0;
    if (var_r5_3 == NULL) {
        goto block_29;
    }
    if ((u32) *var_r5_3 != (u32) M2C_FIELD(arg0, u32 *, 0x168)) {
        goto block_29;
    }
    var_r4_6 = 1;
block_29:
    if (var_r4_6 == 0) {
        goto block_31;
    }
    goto block_32;
block_31:
    var_r5_3 = NULL;
block_32:
    temp_r30_3 = M2C_FIELD(var_r5_3, void **, 0x1D8);
    fn_800EFBD0(temp_r30_3, 0, (s32) var_r5_3, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800EFA48(temp_r30_3, 1, (s32) &sp14Arr[0], (s32) (arg0 + 0x16C));
    fn_800EF830((u32) temp_r30_3, lbl_12_rodata_7E0, lbl_12_rodata_7E0);
block_33:
    return;
}
