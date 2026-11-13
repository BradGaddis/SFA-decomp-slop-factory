#include "types.h"

s32 fn_13_6D34(u32, s32);                           /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
extern void fn_13_8CAC();
extern void fn_13_8D0C();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_478;
__declspec(section ".data") extern M2C_UNK lbl_13_data_140;
__declspec(section ".data") extern f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_6E4;
__declspec(section ".data") extern f32 lbl_13_rodata_718;
__declspec(section ".data") extern f32 lbl_13_rodata_73C;
__declspec(section ".data") extern f32 lbl_13_rodata_75C;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;

u32 fn_13_A0B0(s32 arg0) {
    s32 temp_r3_2;
    u32 temp_ret;
    u32 var_r30;
    s32 var_r28;
    u32 temp_r3;

    memset((u8 *)&lbl_13_bss_478 + 0x260, 0, 0x50);
    memset((u8 *)&lbl_13_bss_478 + 0x2B0, 0, 0x28);
    memset((u8 *)&lbl_13_bss_478 + 0x2DC, 0, 0xE10);
    M2C_FIELD(&lbl_13_bss_478, s16 *, 0x2D8) = 0;
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_8D0C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_13_8CAC);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16CC;
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_13_rodata_75C;
        fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(&lbl_13_data_140, s16 *, 8));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0xB;
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xCC) = (s16) M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xCE) = (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_13_rodata_718;
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_13_rodata_6BC;
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x58);
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(&lbl_13_data_140, f32 *, 0x5C);
        M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) lbl_13_rodata_6E4;
        M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_13_rodata_73C;
        fn_800950A4((u32) ((u8 *)&lbl_13_bss_478 + 0x192C), (u32) ((u8 *)&lbl_13_bss_478 + 0x150C), (u32) (&lbl_80230734 + 0x148));
        fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0x15, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0xF6) = 0x7F;
        var_r30 = temp_r3;
        var_r28 = 0;
        M2C_FIELD(temp_r3, s16 *, 0xF8) = 0x7C;
        M2C_FIELD(temp_r3, s16 *, 0xFA) = 0x7D;
        do {
            /* add `extern f32 fn_13_6D34(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3_2 = fn_13_6D34(temp_r3, var_r28);
            var_r28 += 1;
            M2C_FIELD(var_r30, s32 *, 0x23C) = temp_r3_2;
            var_r30 += 4;
        } while (var_r28 < 9);
        M2C_FIELD(temp_r3, s16 *, 0x232) = fn_800911D4(0x6EU, temp_r3 + 0x80, 0U, temp_r3, ((s32)0), ((s32)0), ((s32)0), lbl_13_rodata_6BC, lbl_13_rodata_6A0);
        M2C_FIELD(temp_r3, s16 *, 0x234) = -1;
        M2C_FIELD(&lbl_13_data_140, s16 *, 0x10) = -1;
        M2C_FIELD(temp_r3, f32 *, 0x1E0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x1E4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x1E8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
    }
    return temp_r3;
}
