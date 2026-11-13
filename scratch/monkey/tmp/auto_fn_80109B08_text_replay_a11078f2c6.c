#include "types.h"
extern u32 fn_8009FA0C();
extern u32 fn_800C92A4();
extern u32 fn_800C92A4();
extern u32 fn_800C92A4();
extern u32 fn_800C92A4();
extern u32 fn_800C92A4();
extern u32 fn_800C92A4();
extern u32 fn_800C92A4();
extern u32 fn_80109C30();

extern void fn_80109F3C();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803863B0;
extern const f32 lbl_8038A078;
extern const f32 lbl_8038A07C;

extern M2C_UNK fn_80109C24;
u32 fn_80109B08(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 var_ctr;
    u32 var_r3;
    u32 var_r4;

    var_r3 = (unsigned int) ((unsigned int (*)(unsigned int, float))((unsigned int)((unsigned int (*)(unsigned int, float))(fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U)))));
    if (var_r3 != 0) {
        fn_80020288(var_r3, 0U);
        M2C_FIELD(var_r3, M2C_UNK **, 0x20) = (int *)(&fn_80109F3C);
        M2C_FIELD(var_r3, u32 (**)(u32), 0x2C) = fn_80109C30;
        M2C_FIELD(var_r3, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_80109C24)))))))))))))));
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        lbl_803863B0 = var_r3;
        fn_800FADE0(lbl_8038A078, lbl_8038A078, lbl_8038A078, lbl_8038A07C, lbl_8038A07C);
        var_r4 = var_r3;
        var_r3 = 0;
        var_ctr = 4;
        do {
            M2C_FIELD(var_r4, s32 *, 0x90) = -1;
            M2C_FIELD(var_r4, f32 *, 0xD0) = (f32) lbl_8038A078;
            M2C_FIELD(var_r4, s32 *, 0xE0) = 0;
            M2C_FIELD(var_r4, s32 *, 0xF0) = -1;
            M2C_FIELD(var_r4, s32 *, 0x100) = 0;
            M2C_FIELD(var_r4, s32 *, 0x94) = -1;
            M2C_FIELD(var_r4, f32 *, 0xD4) = (f32) lbl_8038A078;
            M2C_FIELD(var_r4, s32 *, 0xE4) = 0;
            M2C_FIELD(var_r4, s32 *, 0xF4) = -1;
            M2C_FIELD(var_r4, s32 *, 0x104) = 0;
            M2C_FIELD(var_r4, s32 *, 0x98) = -1;
            M2C_FIELD(var_r4, f32 *, 0xD8) = (int) ((f32) lbl_8038A078);
            M2C_FIELD(var_r4, s32 *, 0xE8) = (int) ((unsigned char *)(0));
            M2C_FIELD(var_r4, s32 *, 0xF8) = -1;
            M2C_FIELD(var_r4, s32 *, 0x108) = 0;
            M2C_FIELD(var_r4, s32 *, 0x9C) = -1;
            M2C_FIELD(var_r4, f32 *, 0xDC) = (f32) lbl_8038A078;
            M2C_FIELD(var_r4, s32 *, 0xEC) = 0;
            M2C_FIELD(var_r4, s32 *, 0xFC) = -1;
            M2C_FIELD(var_r4, s32 *, 0x10C) = 0;
            var_r4 += 0x80;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    return var_r3;
}
