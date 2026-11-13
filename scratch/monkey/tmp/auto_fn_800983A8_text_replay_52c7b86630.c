#include "types.h"
extern u32 saved_reg_lr;
extern u32 fn_80098024();
extern u32 fn_80098028();

M2C_UNK fn_80011CCC(s32, s32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80234558;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80388780;
extern const M2C_UNK lbl_80388798;

extern M2C_UNK fn_80097F80;
extern M2C_UNK fn_80097F84;
u32 fn_800983A8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK sp8;
    s16 temp_r26;
    s16 temp_r3_2;
    u32 temp_r3;
    u32 temp_ret;
    u8 *temp_r30;
    void *temp_r7;

    if ((arg1 < 0) || ((s32) arg1 >= 3)) {
        return 0U;
    }
    temp_r30 = (u8 *)&lbl_80234558 + (arg1 * 0x54);
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x170;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *)(&lbl_80388798);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80098028;
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read (void (*)(...)) from unset register $f2 */));
        temp_r26 = arg2 & 1;
        M2C_FIELD(temp_r3, void (**)(), 0x24) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80098024)))))))))))))))))))))))))))));
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_80097F80)))))))))))))));
        M2C_FIELD(temp_r3, s16 *, 0xE0) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0xE4) = temp_r26;
        M2C_FIELD(temp_r3, s16 *, 0xE6) = 0;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_80097F84);
        fn_800139B8(temp_r3 + 0x138, arg4, arg5, arg3);
        temp_r7 = temp_r30 + (temp_r26 * 0xC);
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) M2C_FIELD(temp_r7, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) M2C_FIELD(temp_r7, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0xF4) = (f32) M2C_FIELD(temp_r7, f32 *, 0xC);
        M2C_FIELD(temp_r3, s16 *, 0xF8) = (s16) M2C_FIELD(temp_r7, f32 *, 0x1C);
        M2C_FIELD(temp_r3, s16 *, 0xFA) = (s16) M2C_FIELD(temp_r7, f32 *, 0x20);
        M2C_FIELD(temp_r3, s16 *, 0xFC) = (s16) M2C_FIELD(temp_r7, f32 *, 0x24);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) (lbl_80388780 - (f32) temp_r26);
        fn_800134B4(M2C_BITWISE(f32, fn_800139B8((u32) &sp8, temp_r3 + 0xF8, 4U, temp_r3 + 0xEC)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x108);
        M2C_FIELD(temp_r3, s16 *, 0xE2) = -1;
        temp_r3_2 = M2C_FIELD(temp_r30, s16 *, 2);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, s16 *, 0xE2) = fn_80067D2C((u32) temp_r3_2, temp_r3, temp_r3 + 0x108, 0U, 0x11FFU);
        }
    }
    return temp_r3;
}
