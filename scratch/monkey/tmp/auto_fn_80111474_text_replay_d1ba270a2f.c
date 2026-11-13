#include "types.h"
extern u32 fn_8011170C();
extern u32 fn_80111718();

extern void fn_80111FF8();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386400;
extern const f32 lbl_8038A380;
extern const f32 lbl_8038A384;
extern const f32 lbl_8038A388;
extern f32 lbl_8038A38C;
extern f32 lbl_8038A390;
extern const f32 lbl_8038A394;
extern const f32 lbl_8038A398;
extern const f32 lbl_8038A39C;
extern const f32 lbl_8038A3A0;
extern f32 lbl_8038A3A4;
extern f32 lbl_8038A3A8;
extern f32 lbl_8038A3AC;
extern const f32 lbl_8038A3B0;
extern const f32 lbl_8038A3B4;
extern const f32 lbl_8038A3B8;
extern const f32 lbl_8038A3BC;
extern const f32 lbl_8038A3C0;
extern f32 lbl_8038A3C4;
extern f32 lbl_8038A3C8;
extern f32 lbl_8038A3CC;
extern const f32 lbl_8038A3D0;
extern const f32 lbl_8038A3D4;
extern f32 lbl_8038A3D8;
extern const f32 lbl_8038A3DC;
extern const f32 lbl_8038A3E0;
extern const f32 lbl_8038A3E4;
extern f32 lbl_8038A3E8;

u32 fn_80111474(u32 arg0) {
    u32 temp_r31;
    u32 var_r3;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        fn_80020288(var_r3, 0U);
        M2C_FIELD(temp_r31, M2C_UNK **, 0x20) = (int *)(&fn_80111FF8);
        M2C_FIELD(temp_r31, u32 (**)(u32, f32), 0x2C) = (unsigned int (*)(unsigned int, float))(fn_80111718);
        M2C_FIELD(temp_r31, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_8011170C)))))))))))))))))))))))));
        M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 1);
        lbl_80386400 = temp_r31;
        M2C_FIELD(temp_r31, f32 *, 0x234) = (f32) lbl_8038A380;
        M2C_FIELD(temp_r31, f32 *, 0x238) = (f32) lbl_8038A384;
        M2C_FIELD(temp_r31, f32 *, 0x23C) = (f32) lbl_8038A388;
        M2C_FIELD(temp_r31, s32 *, 0x240) = 0;
        M2C_FIELD(temp_r31, s32 *, 0x224) = 0;
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0)) {
            fn_800FADE0(lbl_8038A38C, lbl_8038A390, lbl_8038A394, lbl_8038A398, lbl_8038A39C);
            M2C_FIELD(temp_r31, f32 *, 0x7C) = (f32) lbl_8038A3A0;
            fn_800FADE0(lbl_8038A3A4, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0(lbl_8038A3B0, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0(lbl_8038A3B4, lbl_8038A3B8, lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
            fn_800FADE0(lbl_8038A3B4, lbl_8038A3B8, lbl_8038A394, lbl_8038A3C0, lbl_8038A3C0);
            fn_800FADE0(lbl_8038A3B4, lbl_8038A3B8, lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
        } else {
            fn_800FADE0(lbl_8038A3C4, lbl_8038A3C8, lbl_8038A394, lbl_8038A3CC, lbl_8038A3D0);
            fn_800FADE0(lbl_8038A3D4, lbl_8038A3C4, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0(lbl_8038A3D8, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
            fn_800FADE0(lbl_8038A3DC, lbl_8038A3E0, lbl_8038A394, lbl_8038A3C8, lbl_8038A3C8);
            fn_800FADE0(lbl_8038A3E4, lbl_8038A3E8, lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
        }
        var_r3 = (u32) &lbl_802A2B60;
        M2C_FIELD(temp_r31, f32 *, 0x220) = (f32) M2C_FIELD((u32) &lbl_802A2B60, f32 *, 0x164);
    }
    return var_r3;
}
