#include "types.h"
extern u32 fn_80089A24();
extern u32 fn_80089A30();
extern u32 sp28;
extern u32 sp24;
extern u32 sp20;

__declspec(section ".data") extern M2C_UNK lbl_8020B378;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80385DD0;
extern u32 lbl_80385EC0;
extern const f32 lbl_80388448;
extern const f32 lbl_80388460;

u32 fn_8008A020(u32 arg0) {
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    u32 temp_r31;
    u32 var_r3;
    u8 *temp_r30;

    if ((u32) lbl_80385EC0 != 0) {
        fn_8003CE84((u32) &lbl_802B2900, lbl_80385EC0);
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385EC0);
        lbl_80385EC0 = 0;
    }
    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        M2C_FIELD(temp_r31, s16 *, 0xE) = 0x198;
        M2C_FIELD(temp_r31, M2C_UNK **, 0x1C) = &lbl_8020B378;
        if ((void *) lbl_80385DD0 != NULL) {
            temp_r30 = M2C_FIELD(lbl_80385DD0, void **, 0x1C);
            M2C_FIELD(temp_r31, s16 *, 0x5E) = (s16) M2C_FIELD(temp_r30, s16 *, 0x12);
            var_r3 = fn_8001295C((u32) &sp8, (u32) (temp_r30 + 0x14), 0U);
            M2C_FIELD(temp_r31, f32 *, 0x38) = sp20;
            M2C_FIELD(temp_r31, f32 *, 0x3C) = sp24;
            M2C_FIELD(temp_r31, f32 *, 0x40) = sp28;
            M2C_FIELD(temp_r31, f32 *, 0x48) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1C) / lbl_80388460);
            M2C_FIELD(temp_r31, f32 *, 0x4C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) / lbl_80388460);
            M2C_FIELD(temp_r31, f32 *, 0x44) = (f32) M2C_FIELD(temp_r30, f32 *, 0x24);
            M2C_FIELD(temp_r31, f32 *, 0x50) = (f32) M2C_FIELD(lbl_80385DD0, f32 *, 0x38);
            M2C_FIELD(temp_r31, f32 *, 0x54) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x28) / lbl_80388460);
            M2C_FIELD(temp_r31, f32 *, 0x58) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x2C) / lbl_80388460);
            temp_f1 = M2C_FIELD(temp_r31, f32 *, 0x48);
            if (temp_f1 > lbl_80388448) {
                temp_f1_2 = __fres(temp_f1);
                M2C_FIELD(temp_r31, f32 *, 0x54) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x54) * temp_f1_2);
                M2C_FIELD(temp_r31, f32 *, 0x58) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x58) * temp_f1_2);
            } else {
                M2C_FIELD(temp_r31, f32 *, 0x54) = (f32) lbl_80388448;
                M2C_FIELD(temp_r31, f32 *, 0x58) = (f32) lbl_80388448;
            }
        } else {
            M2C_FIELD(temp_r31, s16 *, 0x5E) = 0;
            M2C_FIELD(temp_r31, f32 *, 0x38) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x40) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x48) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x4C) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x44) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x50) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x54) = (f32) lbl_80388448;
            M2C_FIELD(temp_r31, f32 *, 0x58) = (f32) lbl_80388448;
        }
        M2C_FIELD(temp_r31, s16 *, 0x5C) = 0;
        M2C_FIELD(temp_r31, u32 (**)(f32, f32, f32, f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(float, float, float, float, float, float, float, float))(fn_80089A30);
        M2C_FIELD(temp_r31, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80089A24))))))))))))))))))))))))))))))))));
        M2C_FIELD(temp_r31, s8 *, 0x180) = 1;
        M2C_FIELD(temp_r31, f32 *, 0x194) = (f32) lbl_80388448;
        lbl_80385EC0 = temp_r31;
    }
    return var_r3;
}
