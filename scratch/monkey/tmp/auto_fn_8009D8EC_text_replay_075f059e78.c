#include "types.h"
extern u32 fn_8009D224();
extern u32 fn_8009D228();

u32 fn_80106DBC(s32 *, f32 *);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80234D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385FB4;
extern const f32 lbl_80388990;
extern const M2C_UNK lbl_803889C0;
extern const f32 lbl_803889C8;

extern M2C_UNK fn_8009D058;
extern M2C_UNK fn_8009D054;
u32 fn_8009D8EC(u32 arg0) {
    s32 sp8;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r0;
    s16 temp_r28;
    s32 var_r26;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r3;
    void *temp_r27;

    var_r3 = fn_80106DBC(&sp8, &lbl_80385FB4);
    var_f1 = lbl_80385FB4 + (f32) sp8;
    lbl_80385FB4 = var_f1;
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x38);
    if ((u32) temp_r0 < 0xAU) {
        var_r3 = (u32) &lbl_80234D20;
        temp_r27 = (void *)((u32) (u8 *)&lbl_80234D20 + (temp_r0 * 0x30));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (var_f1 == M2C_FIELD(temp_r27, f32 *, 0)) {
            temp_f31 = lbl_80388990;
            var_r26 = 0;
loop_6:
            if (var_r26 < (s32) M2C_FIELD(temp_r27, s32 *, 8)) {
                temp_f28 = (M2C_FIELD(temp_r27, f32 *, 0x24) * (f32) (fn_80015AFC(0U) - 0x80) * temp_f31) + M2C_FIELD(temp_r27, f32 *, 0xC);
                temp_f27 = (M2C_FIELD(temp_r27, f32 *, 0x28) * (f32) (fn_80015AFC(0U) - 0x80) * temp_f31) + M2C_FIELD(temp_r27, f32 *, 0x10);
                temp_f26 = (M2C_FIELD(temp_r27, f32 *, 0x2C) * (f32) (fn_80015AFC(0U) - 0x80) * temp_f31) + M2C_FIELD(temp_r27, f32 *, 0x14);
                temp_f29 = M2C_FIELD(temp_r27, f32 *, 4);
                temp_r28 = fn_80015AFC(0U) << 8;
                temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
                var_f1 = M2C_BITWISE(f32, temp_ret);
                temp_r3 = temp_ret;
                if (temp_r3 != 0) {
                    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x150;
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *) ((void (*)(...)) ((int *)(&lbl_803889C0)));
                    M2C_FIELD(temp_r3, u32 (**)(u32, u32, f32), 0x20) = (unsigned int (*)(unsigned int, unsigned int, float))(fn_8009D228);
                    M2C_FIELD(temp_r3, void (**)(), 0x24) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_8009D224))))))))))))))))))))))))))))))))));
                    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                    M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_8009D058);
                    M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_8009D054)))))))))))))));
                    M2C_FIELD(temp_r3, f32 *, 0xC0) = temp_f28;
                    M2C_FIELD(temp_r3, f32 *, 0xC4) = temp_f27;
                    M2C_FIELD(temp_r3, f32 *, 0xC8) = temp_f26;
                    M2C_FIELD(temp_r3, s16 *, 0xD8) = 0;
                    M2C_FIELD(temp_r3, s16 *, 0xDA) = temp_r28;
                    M2C_FIELD(temp_r3, s16 *, 0xDC) = 0;
                    M2C_FIELD(temp_r3, f32 *, 0x12C) = temp_f28;
                    M2C_FIELD(temp_r3, f32 *, 0x130) = temp_f27;
                    M2C_FIELD(temp_r3, f32 *, 0x134) = temp_f26;
                    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r27, f32 *, 0x18);
                    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(temp_r27, f32 *, 0x1C);
                    M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) M2C_FIELD(temp_r27, f32 *, 0x20);
                    M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r27, f32 *, 0x24);
                    M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(temp_r27, f32 *, 0x28);
                    M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(temp_r27, f32 *, 0x2C);
                    M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_803889C8;
                    M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) lbl_803889C8;
                    M2C_FIELD(temp_r3, f32 *, 0xD4) = (f32) lbl_803889C8;
                    M2C_FIELD(temp_r3, s16 *, 0xDE) = 0;
                    M2C_FIELD(temp_r3, s16 *, 0xE0) = 0;
                    M2C_FIELD(temp_r3, s16 *, 0xE2) = 0;
                    M2C_FIELD(temp_r3, s16 *, 0x13E) = (s16) (fn_80015AFC(0U) << 8);
                    M2C_FIELD(temp_r3, s32 *, 0x140) = (s32) (fn_80015AFC(0U) << 6);
                    M2C_FIELD(temp_r3, s16 *, 0x13C) = 1;
                    M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
                    M2C_FIELD(temp_r3, s16 *, 0x13A) = (s16) ((fn_80015AFC(0U) >> 2) + 0xE0);
                    M2C_FIELD(temp_r3, s32 *, 0x148) = (s32) (fn_80015AFC(0U) << 0xC);
                    M2C_FIELD(temp_r3, f32 *, 0x14C) = temp_f29;
                    var_f1 = M2C_BITWISE(f32, fn_800139B8(temp_r3 + 0xE4, temp_r3 + 0xD8, 4U, temp_r3 + 0xC0));
                }
                var_r26 += 1;
                goto loop_6;
            }
            fn_8001747C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r3 = (u32) M2C_FIELD(arg0, s16 *, 0x38);
            M2C_FIELD(arg0, s16 *, 0x38) = (s16) (var_r3 + 1);
        }
    }
    return var_r3;
}
