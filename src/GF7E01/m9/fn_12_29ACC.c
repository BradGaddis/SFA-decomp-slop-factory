#include "types.h"

M2C_UNK fn_80011CCC(s32, s32);                      /* extern */
extern void fn_12_1FE2C();
extern void fn_12_23680();
extern void fn_12_23684();
extern void fn_12_236D0();
extern void fn_12_236FC();
__declspec(section ".data") extern f32 lbl_12_rodata_D54[];
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F00;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;

u32 fn_12_29ACC(u32 arg0, void *arg1, void *arg2) {
    u32 temp_r3;
    u32 temp_ret;
    f32 d54;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x160;
        fn_8002010C(temp_r3, 4U, 0xC7);
        fn_8001F4C0((void *) temp_r3, 0x12C);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_F00;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = 0xC020;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_12_236FC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *)(&fn_12_236D0);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *)(&fn_12_23684);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_12_23680);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *)(&fn_12_1FE2C);
        M2C_FIELD(temp_r3, s32 *, 0x154) = (s32) ((fn_80015AFC(3) * 0x168) + 0xB400);
        M2C_FIELD(temp_r3, s16 *, 0x15C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x15E) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x158) = (s32) (fn_80015AFC(3) << 8);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x118) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x11A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x11C) = (s16) (fn_80015AFC(3) << 8);
        d54 = lbl_12_rodata_D54[0];
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) (M2C_FIELD(arg2, f32 *, 0) * d54);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) (M2C_FIELD(arg2, f32 *, 4) * d54);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) (M2C_FIELD(arg2, f32 *, 8) * d54);
        M2C_FIELD(temp_r3, s16 *, 0x11E) = (s16) (lbl_80385B00 * ((f32) ((fn_80015AFC(3) - 0x80) << 0xA) * lbl_12_rodata_D98));
        M2C_FIELD(temp_r3, s16 *, 0x120) = (s16) (lbl_80385B00 * ((f32) ((fn_80015AFC(3) - 0x80) << 0xA) * lbl_12_rodata_D98));
        M2C_FIELD(temp_r3, s16 *, 0x122) = (s16) (lbl_80385B00 * ((f32) ((fn_80015AFC(3) - 0x80) << 0xA) * lbl_12_rodata_D98));
        fn_800139B8(temp_r3 + 0x124, temp_r3 + 0x118, 0, temp_r3 + 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x118);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x11A);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x11C);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x124);
    }
    return temp_r3;
}
