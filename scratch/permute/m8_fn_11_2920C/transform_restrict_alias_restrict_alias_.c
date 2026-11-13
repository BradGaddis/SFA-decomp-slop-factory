#include "types.h"

extern s32 fn_11_352E4();                               /* extern */
extern u32 fn_11_353D4();                               /* extern */
extern f32 fn_11_38D38();     /* extern */
extern M2C_UNK fn_11_3C238();                   /* extern */
extern M2C_UNK fn_11_3C9B4();                   /* extern */
extern s16 fn_11_3D8E0();                               /* extern */
extern M2C_UNK fn_11_41ED4();               /* extern */
extern void fn_11_27304();
extern void fn_11_29490();
extern void fn_11_294B4();
extern void fn_11_29540();
extern void fn_11_29BF0();
__declspec(section ".data") extern const f32 lbl_11_rodata_123C;
__declspec(section ".data") extern f32 lbl_11_rodata_1254;
__declspec(section ".data") extern const f32 lbl_11_rodata_1258;
__declspec(section ".data") extern f32 lbl_11_rodata_1278;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_80232E38;
extern M2C_UNK lbl_802B2900;

void fn_11_2920C(u8 const * __restrict arg0, s32 arg1) {
    u8 const *self = arg0;
    u32 temp_r3;
    f32 temp_f1;

    M2C_FIELD(self, s32 *, 0x11C) = arg1;
    M2C_FIELD(self, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(self, s32 *, 0x11C));
    M2C_FIELD(self, u32 *, 0x180) = fn_11_353D4(M2C_FIELD(self, s32 *, 0x11C));
    M2C_FIELD(self, void **, 0x158) = NULL;
    M2C_FIELD(self, u32 *, 0x184) = 0U;
    M2C_FIELD(self, s16 *, 0x1B4) = 0;
    M2C_FIELD(self, s32 *, 0x188) = 0;
    M2C_FIELD(self, s32 *, 0x124) = 0;
    fn_11_41ED4(self, 0x57);
    M2C_FIELD(self, s32 *, 0xA8) = 0x5B0;
    M2C_FIELD(self, void **, 0x158) = (void *) &lbl_80230734;
    if (fn_11_352E4(M2C_FIELD(self, s32 *, 0x11C)) <= 8) {
        goto block_3;
    }
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x400);
    if (temp_r3 == 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3F8;
    M2C_FIELD(self, u32 *, 0x184) = temp_r3;
block_3:
    fn_800950A4((u32) (self + 0x15C), M2C_FIELD(self, u32 *, 0x180), (u32) M2C_FIELD(self, void **, 0x158), (u32) &lbl_80232E38);
    M2C_FIELD(self, s16 *, 0x120) = 0x2CD;
    M2C_FIELD(self, f32 *, 0x12C) = (f32) lbl_11_rodata_1278;
    M2C_FIELD(self, u16 *, 0xC8) = (u16) (M2C_FIELD(self, u16 *, 0xC8) | 0xC000);
    M2C_FIELD(self, M2C_UNK **, 0xC4) = (int *) (&fn_11_29BF0);
    fn_11_3C238(self, M2C_FIELD(self, s32 *, 0x11C));
    temp_f1 = lbl_11_rodata_1254 * fn_11_38D38(M2C_FIELD(self, s32 *, 0x11C), 0xC);
    M2C_FIELD(self, s32 *, 0x150) = (s32) (temp_f1 / lbl_11_rodata_1258);
    M2C_FIELD(self, s32 *, 0x154) = (s32) ((lbl_11_rodata_1254 * fn_11_38D38(M2C_FIELD(self, s32 *, 0x11C), 0xB, &lbl_11_rodata_1254, temp_f1, lbl_11_rodata_1254)) / lbl_11_rodata_1258);
    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_11_rodata_123C;
    M2C_FIELD(self, s16 *, 0x122) = 0;
    M2C_FIELD(self, s16 *, 0xE) = 0x380;
    M2C_FIELD(self, M2C_UNK **, 0x20) = (int *) (&fn_11_29540);
    M2C_FIELD(self, M2C_UNK **, 0x28) = (int *) (&fn_11_29490);
    M2C_FIELD(self, M2C_UNK **, 0x2C) = (int *) (&fn_11_294B4);
    M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) | 1);
    M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
    M2C_FIELD(self, s8 *, 4) = 4;
    fn_80127D0C(self + 0x100, (s32) self, (s32) &fn_11_27304);
    fn_801278A0(M2C_FIELD(self, u32 *, 0x100));
    M2C_FIELD(self, s8 *, 0xAC) = 2;
    M2C_FIELD(self, s32 *, 0x94) = fn_80015AB8(3);
    fn_11_3C9B4(M2C_FIELD(self, s32 *, 0x11C), self + 0x80);
    fn_8003D75C(self);
    return;
}
