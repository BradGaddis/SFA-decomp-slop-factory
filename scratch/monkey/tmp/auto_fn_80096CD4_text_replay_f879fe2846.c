#include "types.h"
extern u32 fn_80096384();
extern u32 fn_80096474();

extern void fn_80096390();
__declspec(section ".data") extern M2C_UNK lbl_8020B7B8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802CEC80;
extern u32 lbl_80385F80;

u32 fn_80096CD4(u32 arg0) {
    M2C_UNK *var_r6;
    s32 var_ctr;
    u32 temp_r3;

    if ((u32) lbl_80385F80 != 0) {
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385F80);
        lbl_80385F80 = 0;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3C;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B7B8;
        M2C_FIELD(temp_r3, u32 (**)(f32, f32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(float, float, float, float, float, float, float, float))(fn_80096474);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *)(&fn_80096390);
        var_r6 = &lbl_802CEC80;
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80096384))))))))))))))))))))))))))))))))))));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
        var_ctr = 2;
        do {
            M2C_FIELD(var_r6, s16 *, 0x26) = 0;
            M2C_FIELD(var_r6, s16 *, 0x52) = 0;
            M2C_FIELD(var_r6, s16 *, 0x7E) = 0;
            M2C_FIELD(var_r6, s16 *, 0xAA) = 0;
            M2C_FIELD(var_r6, s16 *, 0xD6) = 0;
            M2C_FIELD(var_r6, s16 *, 0x102) = 0;
            M2C_FIELD(var_r6, s16 *, 0x12E) = 0;
            M2C_FIELD(var_r6, s16 *, 0x15A) = 0;
            M2C_FIELD(var_r6, s16 *, 0x186) = 0;
            M2C_FIELD(var_r6, s16 *, 0x1B2) = 0;
            M2C_FIELD(var_r6, s16 *, 0x1DE) = 0;
            M2C_FIELD(var_r6, s16 *, 0x20A) = 0;
            M2C_FIELD(var_r6, s16 *, 0x236) = 0;
            M2C_FIELD(var_r6, s16 *, 0x262) = 0;
            M2C_FIELD(var_r6, s16 *, 0x28E) = 0;
            M2C_FIELD(var_r6, s16 *, 0x2BA) = 0;
            M2C_FIELD(var_r6, s16 *, 0x2E6) = 0;
            M2C_FIELD(var_r6, s16 *, 0x312) = 0;
            M2C_FIELD(var_r6, s16 *, 0x33E) = 0;
            M2C_FIELD(var_r6, s16 *, 0x36A) = 0;
            M2C_FIELD(var_r6, s16 *, 0x396) = 0;
            M2C_FIELD(var_r6, s16 *, 0x3C2) = 0;
            M2C_FIELD(var_r6, s16 *, 0x3EE) = 0;
            M2C_FIELD(var_r6, s16 *, 0x41A) = 0;
            M2C_FIELD(var_r6, s16 *, 0x446) = 0;
            M2C_FIELD(var_r6, s16 *, 0x472) = 0;
            M2C_FIELD(var_r6, s16 *, 0x49E) = 0;
            M2C_FIELD(var_r6, s16 *, 0x4CA) = 0;
            M2C_FIELD(var_r6, s16 *, 0x4F6) = 0;
            M2C_FIELD(var_r6, s16 *, 0x522) = 0;
            M2C_FIELD(var_r6, s16 *, 0x54E) = 0;
            M2C_FIELD(var_r6, s16 *, 0x57A) = 0;
            var_r6 += 0x580;
            var_ctr -= 1;
        } while (var_ctr != 0);
        lbl_80385F80 = temp_r3;
        return temp_r3;
    }
    return 0U;
}
