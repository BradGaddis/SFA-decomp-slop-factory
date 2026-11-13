#pragma ppc_unroll_factor_limit 1
#include "types.h"

f32 fn_11_11AF0(void *);                            /* extern */
M2C_UNK fn_11_12628(void *);                        /* extern */
M2C_UNK fn_11_3B674(void *, s32);                   /* extern */
M2C_UNK fn_11_3C120(s32);                           /* extern */
extern f32 lbl_80385B08;

void fn_11_118BC(u8 * __restrict arg0) {
    u8 *self = arg0;
    M2C_UNK sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    void *temp_r3_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f1;
    u32 sp28;
    void *temp_r3;
    void *temp_r3_2;
    f32 temp_f1_2;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;

    u32 sp24;
    s16 temp_r0;
    u32 sp2C;
    u32 sp30;
    u32 sp4C;
    fn_11_3C120(M2C_FIELD(self, s32 *, 0x100));
    fn_8001FDE0(self);
    temp_r0 = M2C_FIELD(self, s16 *, 0xF4);
    switch (temp_r0) {                              /* irregular */
    default:
    case 0x8:
    case 0x6:
        fn_11_12628(self);
        var_f1 = M2C_BITWISE(f32, fn_8001F770((u32) self));
        break;
    case 0x104:
        fn_11_11AF0(self);
        var_f1 = M2C_BITWISE(f32, fn_8001F770((u32) self));
        break;
    case 0x7:
        var_f1 = fn_11_11AF0(self);
        break;
    }
    temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (temp_f1 > (M2C_FIELD(self, f32 *, 0x1A0) * lbl_80385B08)) {
        temp_r3 = self + 0x170;
        fn_8015E904(temp_r3, temp_r3);
        temp_r3_2 = self + 0x170;
        fn_8015E8DC(temp_r3_2, temp_r3_2, M2C_ERROR(/* Read from unset register $r5 */));
        M2C_FIELD(self, f32 *, 0x18C) = (f32) M2C_FIELD(self, f32 *, 0x1A0);
    } else if (temp_f1 < (M2C_FIELD(self, f32 *, 0x19C) * lbl_80385B08)) {
        temp_r3_3 = self + 0x170;
        fn_8015E904(temp_r3_3, temp_r3_3);
        temp_r3_4 = self + 0x170;
        fn_8015E8DC(temp_r3_4, temp_r3_4, M2C_ERROR(/* Read from unset register $r5 */));
        M2C_FIELD(self, f32 *, 0x18C) = (f32) M2C_FIELD(self, f32 *, 0x19C);
    }
    temp_r3_5 = self + 0x80;
    fn_8015E874(temp_r3_5, temp_r3_5, self + 0x170);
    temp_r3_6 = self + 0x170;
    fn_8015E874(temp_r3_6, temp_r3_6, self + 0x180);
    if ((s32) M2C_FIELD(self, s32 *, 0x138) == 0) {
        M2C_FIELD(self, s32 *, 0x104) = (s32) (M2C_FIELD(self, s32 *, 0x104) & 0xFFFFFFFD);
        sp14 = M2C_FIELD(self, f32 *, 0x80);
        sp18 = M2C_FIELD(self, f32 *, 0x84);
        sp1C = M2C_FIELD(self, f32 *, 0x88);
        fn_80065284((u32) &sp14, (u32) &sp20, 0U, 0x20U, M2C_FIELD(self, f32 *, 0x134));
        if (sp24 != -1) {
            M2C_FIELD(self, s32 *, 0x104) = (s32) (M2C_FIELD(self, s32 *, 0x104) | 2);
            temp_f1_2 = sp28 * sp4C;
            temp_f2 = sp2C * sp4C;
            temp_f3 = sp30 * sp4C;
            M2C_FIELD(self, f32 *, 0x80) = (f32) (M2C_FIELD(self, f32 *, 0x80) + temp_f1_2);
            M2C_FIELD(self, f32 *, 0x84) = (f32) (M2C_FIELD(self, f32 *, 0x84) + temp_f2);
            M2C_FIELD(self, f32 *, 0x88) = (f32) (M2C_FIELD(self, f32 *, 0x88) + temp_f3);
            sp8 = temp_f1_2;
            spC = temp_f2;
            sp10 = temp_f3;
            fn_8015E904(&sp8, &sp8);
            fn_8015E8DC(&sp8, &sp8, M2C_ERROR(/* Read from unset register $r5 */));
            temp_r3_7 = self + 0x180;
            fn_8015E874(temp_r3_7, temp_r3_7, &sp8);
        }
    }
    fn_11_3B674(self, M2C_FIELD(self, s32 *, 0x100));
}
