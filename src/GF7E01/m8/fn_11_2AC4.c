#include "types.h"

extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, u32);
extern void fn_80020BC4(void *);
extern void fn_11_22D0(void);
extern void fn_11_3A658(void *);
extern s32 fn_11_3D880(u8 *, s32);
extern f32 fn_11_38D38(u32, s32);
extern u32 fn_11_38B9C(u32);
extern s16 fn_11_3D8E0(u32);
extern const f32 lbl_11_rodata_444;
extern const f32 lbl_11_rodata_460;
extern const f32 lbl_11_rodata_464;
extern const f32 lbl_11_rodata_424;
extern const f32 lbl_11_rodata_468;
extern const f32 lbl_11_rodata_430[];
extern const f32 lbl_11_rodata_434;
extern f32 lbl_80385B08;

void fn_11_2AC4(u8 *obj, u8 *b) {
    f32 f;
    f32 z;
    f32 y;
    f32 x;

    fn_8002010C(obj, 4, 0x1B);
    *(u8 *) (obj + 0xAC) = 2;
    fn_8001F4C0(obj, 0x96);
    *(u32 *) (obj + 0x20) = (u32) fn_11_22D0;
    *(f32 *) (obj + 0xEC) = lbl_11_rodata_460;
    *(f32 *) (obj + 0xF0) = lbl_11_rodata_444;
    x = *(f32 *) (b + 0);
    y = *(f32 *) (b + 4);
    z = *(f32 *) (b + 8);
    *(f32 *) (obj + 0x80) = x;
    *(f32 *) (obj + 0x84) = y;
    *(f32 *) (obj + 0x88) = z;
    *(f32 *) (obj + 0x110) = x;
    *(f32 *) (obj + 0x114) = y;
    *(f32 *) (obj + 0x118) = z;
    *(u32 *) (obj + 0x100) = 0;
    *(u32 *) (obj + 0x104) = 0;
    fn_80020BC4(obj + 0x120);
    *(f32 *) (obj + 0x130) = lbl_11_rodata_464;
    if (*(u32 *) (obj + 0x184) == 0) {
        *(u32 *) (obj + 0xA8) = 0x5F3;
        *(u16 *) (obj + 0xF4) = 2;
    } else {
        *(u32 *) (obj + 0xA8) = fn_11_3D880(*(u8 **) (obj + 0x184), 0);
        f = fn_11_38D38(*(u32 *) (obj + 0x184), 7);
        if (f < lbl_11_rodata_424) {
            *(f32 *) (obj + 0x138) = lbl_11_rodata_424;
        } else {
            *(f32 *) (obj + 0x138) = f;
        }
        f = fn_11_38D38(*(u32 *) (obj + 0x184), 6);
        if (f <= lbl_11_rodata_424) {
            *(f32 *) (obj + 0x134) = lbl_11_rodata_468;
        } else {
            *(f32 *) (obj + 0x134) = f;
        }
        f = fn_11_38D38(*(u32 *) (obj + 0x184), 9);
        if (f <= lbl_11_rodata_424) {
            *(u32 *) (obj + 0x150) = 0x200;
        } else {
            *(u32 *) (obj + 0x150) =
                (s32) (lbl_11_rodata_430[0] * f * lbl_80385B08 / lbl_11_rodata_434);
        }
        fn_8001F4C0(obj, (u16) fn_11_38B9C(*(u32 *) (obj + 0x184)));
        *(u32 *) (obj + 0x154) = 0x10;
        *(u16 *) (obj + 0xF4) = fn_11_3D8E0(*(u32 *) (obj + 0x184));
    }
    if (*(s16 *) (obj + 0xF4) != 0xE1) {
        *(u16 *) (obj + 0xC8) |= 0x8000;
        *(u16 *) (obj + 0xC8) |= 0x4000;
    }
    switch (*(s16 *) (obj + 0xF4)) {
    case 0x1B:
    default:
        *(s16 *) (obj + 0xF6) = 0x87;
        break;
    case 2:
    case 0x1C:
        *(s16 *) (obj + 0xF6) = 0x89;
        break;
    case 0x47:
        *(s16 *) (obj + 0xF6) = 0x85;
        break;
    case 0x101:
        *(s16 *) (obj + 0xF6) = 0x8E;
        break;
    case 0xE1:
        *(s16 *) (obj + 0xF6) = 0x98;
        break;
    }
    fn_11_3A658(obj);
}
