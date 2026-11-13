#include "types.h"
extern u32 fn_80097308();
extern u32 fn_8009730C();

__declspec(section ".data") extern M2C_UNK lbl_8020B7C8;
__declspec(section ".data") extern u8 lbl_802344E0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803886FC;

extern M2C_UNK fn_800970F0;
extern M2C_UNK fn_800970EC;
u32 fn_800976D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_ctr;
    s32 var_r10;
    s32 var_r9;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r5;
    u32 var_r7;
    u8 *var_r6;
    u8 *var_r8;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x280;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *) ((void (*)(...)) (&lbl_8020B7C8));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_8009730C;
        M2C_FIELD(temp_r3, void (**)(), 0x24) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80097308)))))))))))))))))))))))))))))))))))));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float)) (fn_800970F0);
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800970EC)))))))))))))));
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xF4) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xF8) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0xFC) = (s16) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0xFE) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) M2C_FIELD(arg2, s16 *, 4);
        fn_800139B8(temp_r3 + 0xC0, temp_r3 + 0xFC, 4U, temp_r3 + 0xF0);
        M2C_FIELD(temp_r3, s16 *, 0x104) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x106) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x108) = (s16) arg3;
        M2C_FIELD(temp_r3, s16 *, 0x102) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x10C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x110) = 0;
        temp_ret = fn_80067D2C(0x1B0U, temp_r3, temp_r3 + 0xC0, 0U, 0x1FFU);
        M2C_FIELD(temp_r3, s16 *, 0x10A) = temp_ret;
        fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0x10A), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
        var_r8 = &lbl_802344E0;
        var_r7 = temp_r3;
        var_r10 = 0;
        var_r9 = 0;
        do {
            var_r5 = var_r7;
            var_r6 = var_r8;
            var_ctr = 5;
loop_3:
            M2C_FIELD(var_r5, s8 *, 0x11D) = 0;
            M2C_FIELD(var_r5, f32 *, 0x114) = (f32) lbl_803886FC;
            M2C_FIELD(var_r5, f32 *, 0x118) = (f32) lbl_803886FC;
            M2C_FIELD(var_r5, u8 *, 0x11C) = (u8) *var_r6;
            if ((s8) *var_r6 != 0) {
                M2C_FIELD(temp_r3, s16 *, 0x106) = (s16) (M2C_FIELD(temp_r3, s16 *, 0x106) + 1);
            }
            var_r10 += 1;
            if (var_r10 >= 0xA) {
                var_r10 = 0;
            }
            var_r5 += 0xC;
            var_r6 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_3;
            }
            var_r9 += 1;
            var_r8 += 5;
            var_r7 += 0x3C;
        } while (var_r9 < 6);
    }
    return temp_r3;
}
