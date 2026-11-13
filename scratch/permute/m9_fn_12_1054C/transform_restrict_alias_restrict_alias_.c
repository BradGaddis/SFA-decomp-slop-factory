#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_430;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_730;
__declspec(section ".data") extern s32 lbl_12_rodata_738;
__declspec(section ".data") extern f32 lbl_12_rodata_744;
__declspec(section ".data") extern const f32 lbl_12_rodata_74C;
__declspec(section ".data") extern f32 lbl_12_rodata_758;
__declspec(section ".data") extern f32 lbl_12_rodata_75C;
__declspec(section ".data") extern const f32 lbl_12_rodata_764;
__declspec(section ".data") extern f32 lbl_12_rodata_798;
__declspec(section ".data") extern f32 lbl_12_rodata_79C;
__declspec(section ".data") extern f32 lbl_12_rodata_7A0;

void fn_12_1054C(void * __restrict arg0) {
    void *self = arg0;
    u8 sp48[0x30];
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    s32 sp38;
    s32 sp34;
    u32 sp30;
    u32 *sp2C;
    M2C_UNK sp24;
    u32 sp20;
    u32 *sp1C;
    u32 sp18;
    u32 *sp14;
    s16 sp10;
    s16 spE;
    s16 spC;
    s32 sp8;
    M2C_UNK *var_r22;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 *var_r29;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r30;
    u32 *var_r5;
    u8 var_r4;
    u8 var_r4_2;
    void *temp_r22;
    u8 *var_r23;
    u8 *var_r24;
    u8 *var_r30_2;
    u8 *var_r31;

    sp2C = NULL;
    sp34 = M2C_FIELD(&lbl_12_rodata_730, s32 *, 0);
    sp38 = M2C_FIELD(&lbl_12_rodata_730, s32 *, 4);
    sp30 = -1U;
    M2C_FIELD(self, s32 *, 0x2DC) = fn_80015AB8(3);
    M2C_FIELD(self, s32 *, 0x2E0) = fn_80015AB8(3);
    M2C_FIELD(self, f32 *, 0x2D4) = (f32) lbl_12_rodata_744;
    *((s32 *) &temp_f31) = lbl_12_rodata_758;
    M2C_FIELD(self, f32 *, 0x2D8) = (f32) lbl_12_rodata_744;
    var_r22 = &lbl_12_data_430;
    *((s32 *) &temp_f29) = lbl_12_rodata_75C;
    var_r24 = self;
    temp_f30 = lbl_12_rodata_764;
    var_r23 = self;
    var_r30 = 0;
loop_4:
    var_r31 = var_r23;
    var_r28 = 0;
    temp_f28 = temp_f29 * (M2C_FIELD(var_r24, f32 *, 0x2D4) / temp_f30);
loop_5:
    spE = 0;
    sp10 = 0;
    spC = (s16) (-0x4000 / (s32) (4 - var_r28));
    fn_8001295C((s32) &sp48, (s32) &spC, 2);
    sp40 = temp_f28;
    sp3C = M2C_FIELD(var_r22, f32 *, 0);
    sp44 = temp_f31;
    fn_800131C4(&sp3C, &sp3C, &sp48);
    if (var_r28 == 0) {
        goto block_7;
    }
    M2C_FIELD(var_r31, f32 *, 0x214) = (f32) (M2C_FIELD(var_r31, f32 *, 0x208) + sp3C);
    M2C_FIELD(var_r31, f32 *, 0x218) = (f32) (M2C_FIELD(var_r31, f32 *, 0x20C) + sp40);
    M2C_FIELD(var_r31, f32 *, 0x21C) = (f32) (M2C_FIELD(var_r31, f32 *, 0x210) + sp44);
    goto block_8;
block_7:
    M2C_FIELD(var_r31, f32 *, 0x214) = (f32) M2C_FIELD(var_r22, f32 *, 0);
    M2C_FIELD(var_r31, f32 *, 0x218) = (f32) M2C_FIELD(var_r22, f32 *, 4);
    M2C_FIELD(var_r31, f32 *, 0x21C) = (f32) M2C_FIELD(var_r22, f32 *, 8);
block_8:
    var_r28 += 1;
    var_r31 += 0xC;
    if (var_r28 < 4) {
        goto loop_5;
    }
    var_r30 += 1;
    var_r23 += 0x60;
    var_r22 += 0xC;
    var_r24 += 4;
    if ((var_r30 < 2) != 0) {
        goto loop_4;
    }
    var_r30_2 = self;
    var_r29 = &sp34;
    var_r28_2 = 0;
loop_11:
    fn_800D335C((u32) &sp24, (u32) &sp2C, (u32) self, 0x2A0U, 0U, 0U, 0U, 1U, lbl_12_rodata_798);
    var_r4 = 0;
    if (sp2C == NULL) {
        goto block_14;
    }
    if ((u32) *sp2C != sp30) {
        goto block_14;
    }
    var_r4 = 1;
block_14:
    if (!var_r4) {
        goto block_22;
    }
    sp1C = sp2C;
    sp20 = sp30;
    fn_800D32DC(&sp1C, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    sp14 = sp2C;
    sp8 = lbl_12_rodata_738;
    sp18 = sp30;
    fn_800D1834(&sp14, &sp8, -1);
    var_r5 = sp2C;
    var_r4_2 = 0;
    if (var_r5 == NULL) {
        goto block_18;
    }
    if ((u32) *var_r5 != sp30) {
        goto block_18;
    }
    var_r4_2 = 1;
block_18:
    if (var_r4_2 == 0) {
        goto block_20;
    }
    goto block_21;
block_20:
    var_r5 = NULL;
block_21:
    temp_r22 = M2C_FIELD(var_r5, void **, 0x1D8);
    fn_800EFBD0(temp_r22, 0, (s32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800EFA48(temp_r22, 1, (s32) var_r29, (s32) (var_r30_2 + 0x244));
    fn_800EF830((u32) temp_r22, lbl_12_rodata_79C, lbl_12_rodata_7A0);
    fn_800EF7EC(temp_r22, 0, (s32) &lbl_12_rodata_74C, M2C_ERROR(/* Read from unset register $r6 */));
block_22:
    var_r28_2 += 1;
    var_r29 += 4;
    var_r30_2 += 0x60;
    if (var_r28_2 < 2) {
        goto loop_11;
    }
    return;
}
