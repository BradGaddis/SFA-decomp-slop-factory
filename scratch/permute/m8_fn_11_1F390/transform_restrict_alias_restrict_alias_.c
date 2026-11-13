#include "types.h"

extern s32 fn_11_352E4();                               /* extern */
extern u32 fn_11_353D4();                               /* extern */
extern f32 fn_11_38D38();     /* extern */
extern M2C_UNK fn_11_3C238();                   /* extern */
extern M2C_UNK fn_11_3C9B4();                   /* extern */
extern s16 fn_11_3D8E0();                               /* extern */
extern M2C_UNK fn_11_41ED4();               /* extern */
extern void fn_11_1EA9C();
extern void fn_11_1F640();
extern void fn_11_1F6CC();
extern void fn_11_1F6F0();
extern void fn_11_1FC00();
__declspec(section ".data") extern f32 lbl_11_rodata_1038;
__declspec(section ".data") extern const f32 lbl_11_rodata_103C;
__declspec(section ".data") extern f32 lbl_11_rodata_1048;
__declspec(section ".data") extern f32 lbl_11_rodata_104C;
__declspec(section ".data") extern f32 lbl_11_rodata_1060;
extern u8 lbl_80230734_54[];
extern u8 lbl_80232E38_3B4[];
extern M2C_UNK lbl_802B2900;

void fn_11_1F390(u8 const * __restrict arg0, s32 arg1) {
    u8 const *self = arg0;
    f32 temp_f1;
    u32 temp_r3;

    M2C_FIELD(self, s32 *, 0x11C) = arg1;
    M2C_FIELD(self, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(self, s32 *, 0x11C));
    M2C_FIELD(self, u32 *, 0x194) = fn_11_353D4(M2C_FIELD(self, s32 *, 0x11C));
    M2C_FIELD(self, void **, 0x16C) = NULL;
    M2C_FIELD(self, u32 *, 0x198) = 0U;
    M2C_FIELD(self, s16 *, 0x1C8) = 0;
    M2C_FIELD(self, s32 *, 0x19C) = 0;
    M2C_FIELD(self, s32 *, 0x124) = 0;
    fn_11_41ED4(self, 0x31);
    M2C_FIELD(self, s32 *, 0xA8) = 0x16C5;
    M2C_FIELD(self, void **, 0x16C) = (void *) lbl_80230734_54;
    if (fn_11_352E4(M2C_FIELD(self, s32 *, 0x11C)) <= 1) {
        goto block_3;
    }
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x400);
    if (temp_r3 == 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3F8;
    M2C_FIELD(self, u32 *, 0x198) = temp_r3;
block_3:
    fn_800950A4((u32) (self + 0x170), M2C_FIELD(self, u32 *, 0x194), (u32) M2C_FIELD(self, void **, 0x16C), lbl_80232E38_3B4);
    M2C_FIELD(self, s16 *, 0x120) = 0x2CB;
    M2C_FIELD(self, u16 *, 0xC8) = (u16) (M2C_FIELD(self, u16 *, 0xC8) | 0xC000);
    M2C_FIELD(self, M2C_UNK **, 0xC4) = (int *) (&fn_11_1FC00);
    fn_11_3C238(self, M2C_FIELD(self, s32 *, 0x11C));
    temp_f1 = lbl_11_rodata_1048 * fn_11_38D38(M2C_FIELD(self, s32 *, 0x11C), 0xC);
    M2C_FIELD(self, s32 *, 0x150) = (s32) (temp_f1 / lbl_11_rodata_104C);
    M2C_FIELD(self, s32 *, 0x154) = (s32) ((lbl_11_rodata_1048 * fn_11_38D38(M2C_FIELD(self, s32 *, 0x11C), 0xB, &lbl_11_rodata_1048, temp_f1, lbl_11_rodata_1048)) / lbl_11_rodata_104C);
    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_11_rodata_1038;
    M2C_FIELD(self, s16 *, 0x122) = 0;
    M2C_FIELD(self, f32 *, 0x158) = (f32) lbl_11_rodata_1038;
    M2C_FIELD(self, f32 *, 0x15C) = (f32) lbl_11_rodata_103C;
    M2C_FIELD(self, f32 *, 0x12C) = (f32) lbl_11_rodata_1060;
    M2C_FIELD(self, s16 *, 0xE) = 0x290;
    M2C_FIELD(self, M2C_UNK **, 0x20) = (int *) (&fn_11_1F6F0);
    M2C_FIELD(self, M2C_UNK **, 0x28) = (int *) (&fn_11_1F6CC);
    M2C_FIELD(self, M2C_UNK **, 0x2C) = (int *) (&fn_11_1F640);
    M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) | 1);
    M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
    M2C_FIELD(self, s8 *, 4) = 4;
    fn_80127D0C(self + 0x100, (s32) self, (s32) &fn_11_1EA9C);
    fn_801278A0(M2C_FIELD(self, u32 *, 0x100));
    M2C_FIELD(self, s8 *, 0xAC) = 2;
    M2C_FIELD(self, s32 *, 0x94) = fn_80015AB8(3);
    fn_11_3C9B4(M2C_FIELD(self, s32 *, 0x11C), self + 0x160);
    M2C_FIELD(self, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x160);
    M2C_FIELD(self, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x164);
    M2C_FIELD(self, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x168);
    fn_8003D75C(self);
    return;
}
