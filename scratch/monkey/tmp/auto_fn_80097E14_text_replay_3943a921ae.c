#include "types.h"
extern u32 fn_800C9ADC();
extern u32 fn_800C9ADC();
extern u32 fn_800979F8();

M2C_UNK fn_80014854(s32, void (*)());               /* extern */
M2C_UNK fn_80015A30(s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B7D8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802CF7C0;

extern M2C_UNK fn_800979D8;
extern M2C_UNK fn_8009789C;
u32 fn_80097E14(u32 arg0) {
    M2C_UNK *var_r4;
    s32 var_ctr;
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x120;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B7D8;
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        var_r4 = &lbl_802CF7C0;
        var_ctr = 0x10;
        do {
            M2C_FIELD(var_r4, s8 *, 0) = 0;
            M2C_FIELD(var_r4, s8 *, 1) = 0;
            M2C_FIELD(var_r4, s8 *, 2) = 0;
            M2C_FIELD(var_r4, s8 *, 3) = 0;
            M2C_FIELD(var_r4, s8 *, 4) = 0;
            M2C_FIELD(var_r4, s8 *, 5) = 0;
            M2C_FIELD(var_r4, s8 *, 6) = 0;
            M2C_FIELD(var_r4, s8 *, 7) = 0;
            M2C_FIELD(var_r4, s8 *, 8) = 0;
            M2C_FIELD(var_r4, s8 *, 9) = 0;
            M2C_FIELD(var_r4, s8 *, 0xA) = 0;
            M2C_FIELD(var_r4, s8 *, 0xB) = 0;
            M2C_FIELD(var_r4, s8 *, 0xC) = 0;
            M2C_FIELD(var_r4, s8 *, 0xD) = 0;
            M2C_FIELD(var_r4, s8 *, 0xE) = 0;
            M2C_FIELD(var_r4, s8 *, 0xF) = 0;
            M2C_FIELD(var_r4, s8 *, 0x10) = 0;
            M2C_FIELD(var_r4, s8 *, 0x11) = 0;
            M2C_FIELD(var_r4, s8 *, 0x12) = 0;
            M2C_FIELD(var_r4, s8 *, 0x13) = 0;
            M2C_FIELD(var_r4, s8 *, 0x14) = 0;
            M2C_FIELD(var_r4, s8 *, 0x15) = 0;
            M2C_FIELD(var_r4, s8 *, 0x16) = 0;
            M2C_FIELD(var_r4, s8 *, 0x17) = 0;
            M2C_FIELD(var_r4, s8 *, 0x18) = 0;
            M2C_FIELD(var_r4, s8 *, 0x19) = 0;
            M2C_FIELD(var_r4, s8 *, 0x1A) = 0;
            M2C_FIELD(var_r4, s8 *, 0x1B) = 0;
            M2C_FIELD(var_r4, s8 *, 0x1C) = 0;
            M2C_FIELD(var_r4, s8 *, 0x1D) = 0;
            M2C_FIELD(var_r4, s8 *, 0x1E) = 0;
            M2C_FIELD(var_r4, s8 *, 0x1F) = 0;
            var_r4 += 0x20;
            var_ctr -= 1;
        } while (var_ctr != 0);
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32), 0x20) = fn_800979F8;
        M2C_FIELD(temp_r3, void (**)(), 0x2C) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800979D8)))))))))))))));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        fn_80014854(temp_r3 + 0xE0, (void (*)(...)) fn_800979D8);
        fn_80015A30(temp_r3 + 0x40);
        M2C_FIELD(temp_r3, s16 *, 0x110) = fn_80067D2C(0x1B7U, temp_r3, temp_r3 + 0xE0, 0U, 0x1812U);
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, u32), 0xC4) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int)) (fn_8009789C);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
    }
    return temp_r3;
}
