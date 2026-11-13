#include "types.h"
extern u32 fn_801049A4();
extern u32 fn_801049A8();
extern u32 fn_80104904();

M2C_UNK fn_800159AC(s32, s32);                      /* extern */
extern void fn_80104900();
__declspec(section ".data") extern M2C_UNK lbl_8025E8D0;
__declspec(section ".data") extern f32 lbl_8025E960;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80389F28;
extern const f32 lbl_80389F2C;

extern M2C_UNK fn_80104950;
u32 fn_80104D88(u32 arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *temp_r4;
    M2C_UNK *var_r28;
    f32 *var_r29;
    f32 temp_f31;
    u32 temp_r30;
    u32 var_r27;
    u32 var_r3;

    var_r29 = &lbl_8025E960;
    var_r28 = &lbl_8025E8D0;
    var_r27 = 0U;
    do {
        temp_f31 = *var_r29;
        var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
        temp_r30 = var_r3;
        if (temp_r30 != 0) {
            M2C_FIELD(temp_r30, M2C_UNK **, 0xE0) = var_r28;
            M2C_FIELD(temp_r30, s32 *, 0x1CC) = (s32) M2C_FIELD(var_r28, s32 *, 0x24);
            M2C_FIELD(temp_r30, s16 *, 0xC8) = 0x200;
            M2C_FIELD(temp_r30, s32 (**)(void *, void *, s32), 0xC4) = (int (*)(void *, void *, int))(fn_80104904);
            M2C_FIELD(temp_r30, u32 (**)(u32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float)) ((void (*)(...)) ((unsigned int (*)(unsigned int, float, float, float))(fn_801049A8)));
            M2C_FIELD(temp_r30, void (**)(), 0x24) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_801049A4)))))))))))))))))))))))))))))))));
            M2C_FIELD(temp_r30, void (**)(s32), 0x2C) = (void (*)(int)) ((int *) (fn_80104950));
            M2C_FIELD(temp_r30, M2C_UNK **, 0x28) = (int *) (&fn_80104900);
            fn_80020288(var_r3, 2U);
            M2C_FIELD(temp_r30, f32 *, 0x1BC) = temp_f31;
            temp_r4 = M2C_FIELD(temp_r30, M2C_UNK **, 0xE0);
            M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
            M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
            M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
            M2C_FIELD(temp_r30, s32 *, 0x150) = (s32) M2C_FIELD(temp_r4, s32 *, 0x10);
            M2C_FIELD(temp_r30, s32 *, 0x154) = (s32) M2C_FIELD(temp_r4, s32 *, 0x14);
            M2C_FIELD(temp_r30, s32 *, 0x158) = (s32) M2C_FIELD(temp_r4, s32 *, 0x18);
            M2C_FIELD(temp_r30, s32 *, 0x1C4) = (s32) M2C_FIELD(temp_r4, s32 *, 0x1C);
            M2C_FIELD(temp_r30, u32 *, 0x1C8) = (u32) M2C_FIELD(temp_r4, u32 *, 0x20);
            M2C_FIELD(temp_r30, f32 *, 0x160) = (f32) lbl_80389F28;
            M2C_FIELD(temp_r30, f32 *, 0x164) = (f32) lbl_80389F28;
            M2C_FIELD(temp_r30, f32 *, 0x168) = (f32) lbl_80389F28;
            M2C_FIELD(temp_r30, f32 *, 0x15C) = (f32) lbl_80389F2C;
            M2C_FIELD(temp_r30, s32 *, 0x1B8) = (s32) M2C_FIELD(temp_r4, s32 *, 0x18);
            M2C_FIELD(temp_r30, s32 *, 0x1C0) = 0;
            M2C_FIELD(temp_r30, s32 *, 0x34) = 0;
            M2C_FIELD(temp_r30, s32 *, 0x1B0) = 0;
            M2C_FIELD(temp_r30, f32 *, 0x1B4) = (f32) lbl_80389F28;
            fn_8015D1C4();
            fn_8015D840(M2C_FIELD(temp_r30, f32 *, 0x140), M2C_FIELD(temp_r30, f32 *, 0x144), M2C_FIELD(temp_r30, f32 *, 0x148), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            sp8 = M2C_FIELD(temp_r30, s32 *, 0x150);
            spC = M2C_FIELD(temp_r30, s32 *, 0x154);
            sp10 = M2C_FIELD(temp_r30, s32 *, 0x158);
            fn_800FB840(&sp8);
            fn_8015D25C(M2C_ERROR(/* Read from unset register $f1 */));
            fn_800159AC(temp_r30 + 0xF0, temp_r30 + 0x40);
            var_r3 = fn_80067D2C(M2C_FIELD(temp_r30, u32 *, 0x1C8), temp_r30, 0U, temp_r30 + 0xF0, 0x17FFU);
            M2C_FIELD(temp_r30, u16 *, 6) = (u16) (M2C_FIELD(temp_r30, u16 *, 6) | 1);
        }
        var_r27 += 1;
        var_r28 += 0x30;
        var_r29 += 4;
    } while (var_r27 < 3U);
    return var_r3;
}
