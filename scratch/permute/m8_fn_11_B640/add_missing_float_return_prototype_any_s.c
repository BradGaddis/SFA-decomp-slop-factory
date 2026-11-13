#include "types.h"

M2C_UNK fn_11_3C04C(void *, s32, void *, f32);      /* extern */
M2C_UNK fn_11_3C2E4(s16);                           /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_918;
__declspec(section ".data") extern f32 lbl_11_rodata_924;
__declspec(section ".data") extern f32 lbl_11_rodata_92C;
__declspec(section ".data") extern f32 lbl_11_rodata_950;
__declspec(section ".data") extern f32 lbl_11_rodata_954;
__declspec(section ".data") extern f64 lbl_11_rodata_958;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_B640(u8 * __restrict arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10) {
    u8 *self = arg0;
    f32 var_f1;
    u8 *temp_r30;
    s16 temp_r5;
    s32 temp_r0;
    s32 temp_r3;
    u32 temp_ret;
    void *temp_r29;
    s16 temp_r4;
    void *temp_r3_2;
    void *temp_r3_3;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    M2C_FIELD(sp + (-0x60 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (int) ((void *) ((s32) saved_reg_r31));
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    temp_r30 = (void *) (M2C_FIELD(self, void **, 0x10));
    temp_r29 = (void *) (M2C_FIELD(self, s32 *, 0x160) + (M2C_FIELD(self, s32 *, 0x100) * 0x30));
    fn_8001FDE0(self);
    if (((s32) M2C_FIELD(temp_r29, s32 *, 0x20) == (s32) M2C_FIELD(temp_r30, s32 *, 0x12C)) && ((s32) M2C_FIELD(temp_r29, s32 *, 0x24) >= 0)) {
        temp_r5 = M2C_FIELD(temp_r30, s16 *, 0xE0);
        if (temp_r5 != 0) {
            var_f1 = (f32) M2C_FIELD(temp_r30, s16 *, 0xDE) / (f32) temp_r5;
        } else {
            *((s32 *) &var_f1) = lbl_11_rodata_918;
        }
        fn_11_3C04C(temp_r30, M2C_FIELD(temp_r30, s32 *, 0x100), self, var_f1);
        M2C_FIELD(self, u16 *, 0xC8) = (u16) (M2C_FIELD(self, u16 *, 0xC8) | 0xC000);
    }
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(self, s32 *, 0x90) = (s32) ((f32) M2C_FIELD(temp_r30, s32 *, 0x90) + M2C_FIELD(temp_r29, f32 *, 0x10));
        M2C_FIELD(self, s32 *, 0x94) = (s32) ((f32) M2C_FIELD(temp_r30, s32 *, 0x94) + M2C_FIELD(temp_r29, f32 *, 0x14));
        M2C_FIELD(self, s32 *, 0x98) = (s32) ((f32) M2C_FIELD(temp_r30, s32 *, 0x98) + M2C_FIELD(temp_r29, f32 *, 0x18));
        fn_8015D1C4();
        /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8015D484((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015D2A4((u32) M2C_FIELD(temp_r30, s32 *, 0x90), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015EAE8(&arg_sp10, temp_r29);
        fn_8015E874(self + 0x80, temp_r30 + 0x80, &arg_sp10);
        if ((u16) M2C_FIELD(self, u16 *, 0xE2) != 0) {
            if ((s32) M2C_FIELD(temp_r29, s32 *, 0x20) == (s32) M2C_FIELD(temp_r30, s32 *, 0x12C)) {
                M2C_FIELD(self, u16 *, 0xE2) = 0U;
                M2C_FIELD(temp_r30, u32 *, 0x124) = fn_801F6038(M2C_FIELD(temp_r29, s32 *, 0x20), M2C_ERROR(/* Read from unset register $r4 */));
            } else {
                fn_11_3C2E4(M2C_FIELD(self, s16 *, 0xF4));
                M2C_FIELD(self, u16 *, 0xE2) = 0U;
                M2C_FIELD(self, s16 *, 0xDE) = (s16) M2C_FIELD(self, s16 *, 0xE0);
            }
        }
        if ((s32) M2C_FIELD(temp_r30, s32 *, 0x128) == fn_801F6038(M2C_FIELD(temp_r29, s32 *, 0x20), M2C_ERROR(/* Read from unset register $r4 */))) {
            M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_11_rodata_918;
        }
        temp_r4 = M2C_FIELD(temp_r30, s16 *, 0xDE);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if ((lbl_11_rodata_950 * ((f32) temp_r4 / (f32) M2C_FIELD(temp_r30, s16 *, 0xE0))) == M2C_FIELD(temp_r29, f32 *, 0x1C)) {
            fn_80067A14((u32) M2C_FIELD(self, s16 *, 0xDC), temp_r4 ^ 0x80000000, (u32) &lbl_11_rodata_958);
            temp_r3 = M2C_FIELD(temp_r29, s32 *, 0x20);
            if (temp_r3 == (s32) M2C_FIELD(temp_r30, s32 *, 0x12C)) {
                M2C_FIELD(temp_r30, s32 *, 0x12C) = (s32) (temp_r3 + 1);
                if (M2C_FIELD(temp_r30, s16 *, 0xDE) <= 0) {
                    fn_8010A594(self + 0x80);
                }
            }
            M2C_FIELD(self, s16 *, 0xDE) = 0;
            fn_8015E8A8(&arg_sp10, self + 0x80, temp_r30 + 0x80);
            fn_8015E904(&arg_sp10, &arg_sp10);
            fn_8015E8DC(self + 0x120, &arg_sp10, (s32) &lbl_11_rodata_924);
            M2C_FIELD(self, s32 *, 0x110) = (s32) (fn_80015AB8(0) - 0x80);
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            return;
        }
        return;
    case 1:
        temp_r3_2 = self + 0x80;
        M2C_FIELD(self, u16 *, 0xC8) = (u16) (M2C_FIELD(self, u16 *, 0xC8) & 0x3FFF);
        M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) - M2C_FIELD(self, s32 *, 0x110));
        fn_8015E874(temp_r3_2, temp_r3_2, self + 0x120);
        temp_r3_3 = self + 0x120;
        fn_8015E874(temp_r3_3, temp_r3_3, self + 0x130);
        M2C_FIELD(self, f32 *, 0x104) = (f32) -((lbl_11_rodata_954 * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x104));
        if (M2C_FIELD(self, f32 *, 0x104) < lbl_11_rodata_92C) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        }
        break;
    }
}
