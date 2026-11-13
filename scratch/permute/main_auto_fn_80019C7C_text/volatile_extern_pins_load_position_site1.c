#include "types.h"

extern s32 fn_80177C48(s32);
extern void fn_80177DE8(u32, u32);
extern void fn_80177E2C(u32, u32);
extern void fn_80177E7C(u32, f32, f32, f32);
extern void fn_80177EC8(u32, u32, f32, f32, f32);
extern void fn_80177EF0(u32, u32, f32, f32, f32);
extern void fn_80177F18(u32, u32);
extern void fn_80177F38(f32, f32, f32);
extern s32 lbl_80385C38;
extern volatile $s32 $lbl_80385C3C;
extern u8 lbl_802227E0[];

void fn_80019C7C(f32 farg0, f32 farg1, f32 farg2) {
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;

    lbl_80385C38 = 0;
    lbl_80385C3C = 0;
    fn_80177C48((s32) lbl_802227E0);
    fn_80177F38(M2C_FIELD(lbl_802227E0, f32 *, 0), M2C_FIELD(lbl_802227E0, f32 *, 4), M2C_FIELD(lbl_802227E0, f32 *, 8));
    fn_80177E2C(0U, 1U);
    temp_r4 = lbl_802227E0 + 0xC;
    fn_80177EC8(0U, (u32) temp_r4, M2C_FIELD(lbl_802227E0, f32 *, 0xC), M2C_FIELD(temp_r4, f32 *, 4), M2C_FIELD(temp_r4, f32 *, 8));
    temp_r4_2 = lbl_802227E0 + 0xC;
    fn_80177EF0(0U, (u32) temp_r4_2, M2C_FIELD(temp_r4_2, f32 *, 0xC), M2C_FIELD(temp_r4_2, f32 *, 0x10), M2C_FIELD(temp_r4_2, f32 *, 0x14));
    temp_r4_3 = lbl_802227E0 + 0x24;
    fn_80177E7C(0U, M2C_FIELD(lbl_802227E0, f32 *, 0x24), M2C_FIELD(temp_r4_3, f32 *, 4), M2C_FIELD(temp_r4_3, f32 *, 8));
    fn_80177F18(0U, 0x80U);
    fn_80177DE8(0U, 1U);
}
