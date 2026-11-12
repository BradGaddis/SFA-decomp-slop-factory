#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern u32 lbl_8025EBF8;
extern u32 lbl_803863B0;
extern const f32 lbl_8038A078;
extern const f32 lbl_8038A07C;

void fn_80109F3C();
void fn_80109C30();
void fn_80109C24();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
void fn_80020288(u32 arg0, s32 arg1);
void fn_800FADE0(void *arg0, s32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

u32 fn_80109B08(u32 arg0) {
    u32 var_r3;
    u8 *p;
    s32 i;
    s32 j;

    var_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (var_r3 != 0) {
        p = (u8 *) var_r3;
        fn_80020288(var_r3, 0);
        M2C_FIELD(var_r3, u32 *, 0x20) = (u32) fn_80109F3C;
        M2C_FIELD(var_r3, u32 *, 0x2C) = (u32) fn_80109C30;
        M2C_FIELD(var_r3, u32 *, 0x28) = (u32) fn_80109C24;
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        lbl_803863B0 = var_r3;
        fn_800FADE0(p + 0x40, 4, lbl_8025EBF8, lbl_8038A078, lbl_8038A078,
                    lbl_8038A078, lbl_8038A07C, lbl_8038A07C);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                *(u32 *) (p + 0x90 + i * 0x80 + j * 4) = 0xFFFFFFFF;
                *(f32 *) (p + 0xD0 + i * 0x80 + j * 4) = lbl_8038A078;
                *(u32 *) (p + 0xE0 + i * 0x80 + j * 4) = 0;
                *(u32 *) (p + 0xF0 + i * 0x80 + j * 4) = 0xFFFFFFFF;
                *(u32 *) (p + 0x100 + i * 0x80 + j * 4) = 0;
            }
        }
    }
    return var_r3;
}
