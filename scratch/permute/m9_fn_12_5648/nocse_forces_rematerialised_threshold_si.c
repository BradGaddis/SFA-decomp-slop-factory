#include "types.h"

M2C_UNK fn_800D13CC(s32 *, void *, M2C_UNK, M2C_UNK, s32 *, M2C_UNK, f32); /* extern */
M2C_UNK fn_800D1FE0(s32 *, M2C_UNK, s32, M2C_UNK *); /* extern */
__declspec(section ".data") extern s32 lbl_12_rodata_1F0;
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_2A4;
__declspec(section ".data") extern f32 lbl_12_rodata_2F8;
__declspec(section ".data") extern const f32 lbl_12_rodata_300;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_12_5648(void * __restrict arg0, s32 arg1) {
    void *self = arg0;
    M2C_UNK sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r30;
    u8 *var_r29;
    u8 *var_r5;
    void *temp_r6;
    u16 temp_r4;

    if ((s32) M2C_FIELD(M2C_FIELD(self, void **, 0x368), u8 *, 0x1F0) == 1) {
        temp_f1 = M2C_FIELD(self, f32 *, 0x374);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f1 == lbl_12_rodata_234) {
            if ((u16) M2C_FIELD(self, u16 *, 8) == 0) {
                if ((s8) M2C_FIELD(self, u8 *, 0x378) != (s8) M2C_FIELD(self, u8 *, 0x379)) {
                    var_r29 = self;
                    fn_800D335C((u32) &sp34, (u32) &lbl_80386170, 0U, 0x225U, 0U, 0U, 0U, 1U, lbl_12_rodata_2F8);
                    sp2C = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp30 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D235C(&sp2C);
                    sp24 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp28 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2044((u32) &sp24, 1U);
                    sp1C = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp20 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D1FE0(&sp1C, 0x50, M2C_FIELD(&lbl_80386170, s32 *, 0), &lbl_80386170);
                    sp14 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp18 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    if (fn_800D14F0(&sp14, 0x100, M2C_FIELD(&lbl_80386170, s32 *, 0), (s32) &lbl_80386170) != 0) {
                        var_r30 = 0;
loop_11:
                        if (var_r30 < (s8) M2C_FIELD(self, u8 *, 0x378)) {
                            if (var_r30 == (s8) M2C_FIELD(self, u8 *, 0x379)) {
                                fn_8009145C(0x46U, (u32) (var_r29 + 0x70), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_240, lbl_12_rodata_234);
                                sp8 = lbl_12_rodata_1F0;
                                spC = M2C_FIELD(&lbl_80386170, s32 *, 0);
                                sp10 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                                fn_800D13CC(&spC, var_r29 + 0x70, 0, 0, &sp8, 0, lbl_12_rodata_240);
                                M2C_FIELD(self, u8 *, 0x379) = (u8) (M2C_FIELD(self, u8 *, 0x379) + 1);
                                temp_r3 = M2C_FIELD(var_r29, s32 *, 0x34);
                                keep the source, add -opt nocse so 0 is reloaded per chain {
                                    fn_80067B58((u32) temp_r3);
                                }
                                M2C_FIELD(self, f32 *, 0x374) = (f32) lbl_12_rodata_2A4;
                            }
                            var_r30 += 1;
                            var_r29 += 0xC0;
                            goto loop_11;
                        }
                        return;
                    }
                    fn_800C9B60(&lbl_80386170);
                }
            } else {
                var_r5 = self;
                var_ctr = arg1;
                if ((arg1 > 0) != 0) {
loop_15:
                    temp_r6 = M2C_FIELD(var_r5, void **, 0x328);
                    if ((u32) M2C_FIELD(temp_r6, u32 *, 0) == (u32) M2C_FIELD(var_r5, u32 *, 0x32C)) {
                        temp_r4 = M2C_FIELD(temp_r6, u16 *, 0x100);
                        if (!(temp_r4 & 0x4000)) {
                            M2C_FIELD(temp_r6, u16 *, 0x100) = (u16) (temp_r4 | 0x6000);
                            M2C_FIELD(self, f32 *, 0x374) = (f32) lbl_12_rodata_300;
                            return;
                        }
                    }
                    var_r5 += 8;
                    var_ctr -= 1;
                    if (var_ctr == 0) {
                        return;
                    }
                    goto loop_15;
                }
            }
        } else {
            M2C_FIELD(self, f32 *, 0x374) = (f32) (temp_f1 - lbl_80385B08);
        }
    }
}
