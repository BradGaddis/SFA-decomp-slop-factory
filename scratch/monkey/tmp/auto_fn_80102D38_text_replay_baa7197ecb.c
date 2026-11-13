#include "types.h"
extern u32 sp20;
extern u32 sp1C;
extern u32 sp30;
extern u32 sp2C;
extern u32 sp28;
extern u32 fn_80102E88();
extern u32 sp44;
extern u32 fn_80102E94();
extern u32 fn_80103C58();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_803862D8;
extern f32 lbl_803862DC;
extern f32 lbl_803862E0;
extern f32 lbl_803862E4;
extern u32 lbl_80386350;
extern const f32 lbl_80389E80;
extern const f32 lbl_80389E84;
extern const f32 lbl_80389E88;
extern const f32 lbl_80389E8C;
extern f32 lbl_80389E90;

u32 fn_80102D38(u32 arg0) {
    u32 var_r3;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x190U);
    if (var_r3 != 0) {
        lbl_80386350 = var_r3;
        M2C_FIELD(var_r3, f32 *, 0x48) = (f32) lbl_80389E80;
        M2C_FIELD(var_r3, f32 *, 0x50) = (f32) lbl_80389E84;
        M2C_FIELD(var_r3, f32 *, 0x54) = (f32) lbl_80389E84;
        M2C_FIELD(var_r3, f32 *, 0x60) = (f32) lbl_80389E88;
        M2C_FIELD(var_r3, f32 *, 0x64) = (f32) lbl_80389E88;
        M2C_FIELD(var_r3, s32 *, 0x68) = 0;
        M2C_FIELD(var_r3, s32 *, 0x6C) = 0;
        M2C_FIELD(var_r3, f32 *, 0x70) = (f32) lbl_80389E88;
        M2C_FIELD(var_r3, f32 *, 0x74) = (f32) lbl_80389E88;
        M2C_FIELD(var_r3, f32 *, 0x78) = (f32) lbl_80389E88;
        M2C_FIELD(var_r3, f32 *, 0x7C) = (f32) lbl_80389E88;
        M2C_FIELD(var_r3, s32 *, 0x80) = 0x01000014;
        M2C_FIELD(var_r3, u32 (**)(u32), 0x20) = fn_80103C58;
        M2C_FIELD(var_r3, u32 (**)(u32, u32, u32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, float, float, float, float, float, float))(fn_80102E94);
        M2C_FIELD(var_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80102E88))))))))))))))))))))))))))))));
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        M2C_FIELD(var_r3, s32 *, 0xFC) = -0x8000;
        M2C_FIELD(var_r3, s32 *, 0x110) = -0x8000;
        M2C_FIELD(var_r3, s8 *, 0x188) = 1;
        M2C_FIELD(var_r3, u8 *, 0xF4) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x15);
        M2C_FIELD(var_r3, s32 *, 0x100) = -0x8000;
        M2C_FIELD(var_r3, s32 *, 0x114) = -0x8000;
        M2C_FIELD(var_r3, s8 *, 0x189) = 1;
        M2C_FIELD(var_r3, u8 *, 0xF5) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x5D);
        M2C_FIELD(var_r3, s32 *, 0x104) = -0x8000;
        M2C_FIELD(var_r3, s32 *, 0x118) = -0x8000;
        M2C_FIELD(var_r3, s8 *, 0x18A) = 1;
        M2C_FIELD(var_r3, u8 *, 0xF6) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA5);
        M2C_FIELD(var_r3, s32 *, 0x108) = -0x8000;
        M2C_FIELD(var_r3, s32 *, 0x11C) = -0x8000;
        M2C_FIELD(var_r3, s8 *, 0x18B) = 1;
        M2C_FIELD(var_r3, u8 *, 0xF7) = (u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xED);
        M2C_FIELD(var_r3, s32 *, 0x124) = -0x8000;
        lbl_803862D8 = lbl_80389E8C;
        lbl_803862DC = lbl_80389E84;
        lbl_803862E0 = lbl_80389E90;
        lbl_803862E4 = lbl_80389E84;
        M2C_FIELD(lbl_80386350, s32 *, 0x17C) = 1;
        var_r3 = lbl_80386350;
        M2C_FIELD(var_r3, u8 *, 0x95) = (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8);
    }
    return var_r3;
}
