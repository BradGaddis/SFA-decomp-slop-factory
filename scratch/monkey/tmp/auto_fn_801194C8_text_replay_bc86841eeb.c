#include "types.h"
extern u32 fn_8011A06C();
extern u32 fn_801196B0();
extern u32 fn_8011A950();

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_8038A5CC;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;

extern M2C_UNK fn_801196AC;
u32 fn_801194C8(u32 arg0) {
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 *temp_r31;
    s32 *temp_r3;

    temp_r31 = M2C_FIELD(arg0, s32 **, 0x10);
    fn_8002010C(arg0, 2U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    M2C_FIELD(arg0, s16 *, 0xC8) = 0x8100;
    M2C_FIELD(arg0, u32 (**)(u32, u32, u32), 0xC4) = fn_8011A950;
    M2C_FIELD(arg0, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) ((void (*)(void *)) (fn_801196B0));
    M2C_FIELD(arg0, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8011A06C);
    M2C_FIELD(arg0, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_801196AC)))))))))))))));
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
    M2C_FIELD(arg0, s8 *, 0xEC) = 1;
    M2C_FIELD(arg0, s8 *, 0xED) = -1;
    M2C_FIELD(arg0, s16 *, 0xE2) = 0xA;
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) (lbl_8038A5CC * ((f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x232) / (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x230)));
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
    M2C_FIELD(arg0, s8 *, 0xE0) = 0;
    M2C_FIELD(arg0, s8 *, 0xE1) = 0;
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
    M2C_FIELD(arg0, s32 *, 0x138) = 0;
    M2C_FIELD(arg0, s32 *, 0x134) = 0;
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
    M2C_FIELD(arg0, s32 *, 0xA8) = 0x250;
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A5D4;
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A5D4;
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A5D4;
    M2C_FIELD(arg0, s8 *, 0x17D) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(temp_r31, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(temp_r31, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(temp_r31, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(temp_r31, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(temp_r31, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(temp_r31, f32 *, 0x88);
    M2C_FIELD(arg0, s8 *, 0xAC) = 5;
    M2C_FIELD(arg0, s16 *, 0x180) = -1;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A5D4;
    sp8 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    spA = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    spC = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_80014E84(arg0 + 0x40, (u32) &sp8, 0U, arg0 + 0x80);
    M2C_FIELD(arg0, s32 **, 0x220) = (s32 *) M2C_FIELD(arg0, s32 **, 0x10);
    temp_r3 = M2C_FIELD(arg0, s32 **, 0x10);
    M2C_FIELD(arg0, s32 *, 0x224) = (s32) *temp_r3;
    return (u32) temp_r3;
}
