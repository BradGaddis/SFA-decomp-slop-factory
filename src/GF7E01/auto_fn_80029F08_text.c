#include "types.h"
extern u32 fn_8003D6F0();
extern u32 fn_80029A8C();
extern u32 fn_80029AD0();

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038711C;
extern const f32 lbl_80387128;
extern const f32 lbl_8038712C;
extern const f64 lbl_80387130;

u32 fn_80029F08(u32 arg0, u32 arg1) {
    u8 sp30[64] __attribute__((aligned(16)));
    u8 sp2C;
    u8 sp28;
    u8 sp24;
    u8 sp20;
    M2C_UNK sp18;
    u8 sp14;
    u8 sp10;
    u32 temp_r3;
    volatile f64 sp70;
    volatile f64 sp78;

    memset(sp30, 0, 0x40);
    M2C_FIELD(sp30, f32 *, 0x30) = M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(sp30, f32 *, 0x34) = M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(sp30, f32 *, 0x38) = M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(sp30, f32 *, 0x3C) = lbl_8038712C;
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x130);
    if (temp_r3 == 0) {
        goto block_5;
    }
    M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float))(fn_80029AD0);
    M2C_FIELD(temp_r3, void (**)(s32), 0x24) = (void (*)(int))(fn_80029A8C);
    M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_8003D6F0);
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x130;
    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_8038711C;
    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_8038711C;
    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_8038711C;
    M2C_FIELD(temp_r3, f32 *, 0x80) = M2C_FIELD(sp30, f32 *, 0x30);
    M2C_FIELD(temp_r3, f32 *, 0x84) = M2C_FIELD(sp30, f32 *, 0x34);
    M2C_FIELD(temp_r3, f32 *, 0x88) = M2C_FIELD(sp30, f32 *, 0x38);
    M2C_FIELD(temp_r3, f64 *, 0xE0) = M2C_FIELD(sp30, f64 *, 0);
    M2C_FIELD(temp_r3, f64 *, 0xE8) = M2C_FIELD(sp30, f64 *, 8);
    M2C_FIELD(temp_r3, f64 *, 0xF0) = M2C_FIELD(sp30, f64 *, 0x10);
    M2C_FIELD(temp_r3, f64 *, 0xF8) = M2C_FIELD(sp30, f64 *, 0x18);
    M2C_FIELD(temp_r3, f64 *, 0x100) = M2C_FIELD(sp30, f64 *, 0x20);
    M2C_FIELD(temp_r3, f64 *, 0x108) = M2C_FIELD(sp30, f64 *, 0x28);
    M2C_FIELD(temp_r3, f64 *, 0x110) = (f64) M2C_FIELD(sp30, f32 *, 0x30);
    M2C_FIELD(temp_r3, f64 *, 0x118) = (f64) M2C_FIELD(sp30, f32 *, 0x38);
    M2C_FIELD(temp_r3, f64 *, 0x110) = (f32) lbl_8038711C;
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_8038711C;
    M2C_FIELD(temp_r3, f64 *, 0x118) = (f32) lbl_8038711C;
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x261;
    M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_8038712C;
    M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_8038712C;
    M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_8038712C;
    M2C_FIELD(temp_r3, s16 *, 0xCC) = (s16) arg1;
    sp70 = (f64) (s16) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E2);
    sp78 = (f64) (s16) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E0);
    M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) (lbl_80387128 * ((f32) ((sp70 - lbl_80387130) / (sp78 - lbl_80387130))));
    sp10 = 0;
    if (sp10 != 0) {
        sp14 = 0;
    } else {
        sp14 = -1;
    }
    fn_800D335C((u32) &sp18, (u32) &sp10, temp_r3, 0x56U, 0U, 0U, 0U, 1U, lbl_8038712C);
    sp20 = sp10;
    sp24 = sp14;
    fn_800D2EF8(&sp20, temp_r3 + 0x40);
    sp28 = sp10;
    sp2C = sp14;
    fn_800D32DC(&sp28, 1, sp10, lbl_8038711C);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x34) + 1);
block_5:
    return temp_r3;
}
