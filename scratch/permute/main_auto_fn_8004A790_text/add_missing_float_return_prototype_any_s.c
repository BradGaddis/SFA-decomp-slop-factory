#include "types.h"
extern u32 fn_8004AB50();
extern u32 fn_8004AC68();
extern u32 fn_8004ADD8();
extern u32 fn_8004AE38();
extern u32 fn_80050DD8();
extern u32 fn_80050DB0();

M2C_UNK fn_80047A38(u32);                           /* extern */
M2C_UNK fn_80047A90();                      /* extern */
M2C_UNK fn_80047C18(u32, M2C_UNK);                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227990;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_803851F8;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_80387814;
extern const f32 lbl_80387818;
extern const f32 lbl_8038781C;
extern const f64 lbl_80387820;

u32 fn_8004A790(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f1_2;
    s32 *temp_r3_3;
    s32 var_r6;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x3F0U);
    if (temp_r3) {
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0xF0U);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0x2C0) = temp_r3_2;
            fn_8005E0BC(temp_r3_2 + 0x38);
            M2C_FIELD(temp_r3_2, f32 *, 0x90) = (f32) lbl_80387808;
            M2C_FIELD(temp_r3_2, f32 *, 0x94) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3_2, f32 *, 0x98) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, s8 *, 0x100) = 0;
            M2C_FIELD(temp_r3, u16 *, 0x102) = 0xDU;
            fn_800466A4((void *) temp_r3, 0, (s32) arg3);
            if ((s32) arg3 == 0) {
                var_f1 = M2C_BITWISE(f32, fn_800483B8(temp_r3, 0U));
            } else {
                var_f1 = M2C_BITWISE(f32, fn_800483B8(temp_r3, 2U));
            }
            M2C_FIELD(temp_r3, s8 *, 0x158) = 0;
            fn_8002010C(temp_r3, 6U, var_f1, M2C_ERROR(/* Read from unset register $f2 */));
            M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(temp_r3, s16 *, 0x25E), temp_r3, 0U, temp_r3 + 0x40, M2C_FIELD(temp_r3, u16 *, 0x102) | 0x1802);
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2020);
            M2C_FIELD(temp_r3, s32 (**)(s32, s32, s32), 0xC4) = (int (*)(int, int, int))(fn_80050DB0);
            M2C_FIELD(temp_r3, s8 *, 0xE6) = 6;
            M2C_FIELD(temp_r3, u32 (**)(u32), 0xF4) = fn_80050DD8;
            sp8 = M2C_FIELD(arg1, f32 *, 0);
            temp_f2 = M2C_FIELD(&lbl_80227990, f32 *, 0) + M2C_FIELD(&lbl_80227990, f32 *, 0x18);
            spC = M2C_FIELD(arg1, f32 *, 4) + temp_f2;
            temp_f4 = M2C_FIELD(arg1, f32 *, 8);
            sp10 = temp_f4;
            sp14 = lbl_8038780C;
            sp18 = lbl_80387810;
            sp1C = lbl_8038780C;
            var_f1_2 = M2C_BITWISE(f32, fn_80061F84((u32) &sp8, (u32) &sp14, (u32) &sp20, temp_r3, 2U, lbl_80387814, temp_f2, lbl_8038780C, temp_f4, M2C_FIELD(&lbl_80227990, f32 *, 0)));
            if (var_f1_2 < lbl_8038780C) {
                var_f1_2 = lbl_8038780C;
            }
            M2C_FIELD(temp_r3, f32 *, 0x33C) = (f32) M2C_FIELD(arg1, f32 *, 0);
            M2C_FIELD(temp_r3, f32 *, 0x340) = (f32) (var_f1_2 + (M2C_FIELD(arg1, f32 *, 4) + *((u8 *)&lbl_803851F8 + (M2C_FIELD(temp_r3, u8 *, 0x155) * 4))));
            M2C_FIELD(temp_r3, f32 *, 0x344) = (f32) M2C_FIELD(arg1, f32 *, 8);
            M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x33C);
            M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x340);
            M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x344);
            M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (s16) arg2;
            M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
            fn_8003A450(temp_r3 + 0x104);
            M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
            fn_80047A90(temp_r3);
            fn_80047A38(temp_r3);
            fn_80047334((void *) temp_r3);
            fn_800464D8((s32) temp_r3);
            fn_80047C18(temp_r3, 0);
            temp_r4 = M2C_FIELD(temp_r3, u32 *, 0x2C0);
            M2C_FIELD(temp_r4, s8 *, 0xD0) = 0;
            fn_80047A90(temp_r3, temp_r4);
            M2C_FIELD(temp_r3, s8 *, 0x2D0) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x2D1) = 0;
            var_r6 = -1;
            M2C_FIELD(temp_r3, f32 *, 0x2E0) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2DC) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2D8) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2E4) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2F0) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2EC) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2E8) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2F4) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2F8) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2FC) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x330) = (f32) lbl_80387818;
            M2C_FIELD(temp_r3, s8 *, 0x334) = 2;
            M2C_FIELD(temp_r3, s8 *, 0x335) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x336) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x338) = (f32) lbl_8038780C;
            temp_f1 = (f32) (s16) arg2;
            M2C_FIELD(temp_r3, f32 *, 0x2C4) = (f32) (temp_f1 / lbl_8038781C);
            M2C_FIELD(temp_r3, f32 *, 0x2C8) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, f32 *, 0x2CC) = (f32) lbl_8038780C;
            M2C_FIELD(temp_r3, s8 *, 0x3D0) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x3D4) = -1;
            M2C_FIELD(temp_r3, s32 *, 0x3D8) = -1;
            M2C_FIELD(temp_r3, s32 **, 0x3DC) = NULL;
            temp_r3_3 = M2C_FIELD(temp_r3, s32 **, 0x3DC);
            if (temp_r3_3 != NULL) {
                var_r6 = *temp_r3_3;
            }
            M2C_FIELD(temp_r3, s32 *, 0x3E0) = var_r6;
            fn_8008C92C(temp_r3 + 0x80, temp_r3 + 0x370, temp_r3 + 0x3A0, temp_r3 + 0x360, temp_r3, 6U, -1U, temp_f1, (f32) lbl_80387820, lbl_8038780C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            M2C_FIELD(temp_r3, s16 *, 0x3C4) = 1;
            fn_80049B98(temp_r3);
            fn_800447A4(temp_r3, 0U, 0U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
            fn_800447A4(temp_r3, 1U, 0U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
            fn_80020288((s32) temp_r3, 6);
            M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float, float))(fn_8004AE38);
            M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8004ADD8);
            M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = fn_8004AC68;
            M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_8004AB50);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            goto block_12;
        }
        fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        return 0U;
    }
block_12:
    return temp_r3;
}
