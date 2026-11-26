#include "types.h"
#include "m2c_macros.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, u32, s32);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80067D2C(u32, void *, u32, void *, u32);
extern s32 fn_80015AFC(s32);
extern void fn_80123974(void *, void *, s32);

extern void fn_12_5CB4(void);
extern void fn_12_5CE0(void);
extern void fn_12_5EC0(void);
extern u32 fn_801239BC(void);

__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_23C;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_250;
__declspec(section ".data") extern f32 lbl_12_rodata_254;
__declspec(section ".data") extern f32 lbl_12_rodata_298;
__declspec(section ".data") extern f32 lbl_12_rodata_2D4;
__declspec(section ".data") extern f32 lbl_12_rodata_304;
__declspec(section ".data") extern f32 lbl_12_rodata_308;
__declspec(section ".data") extern f32 lbl_12_rodata_30C;
extern u8 lbl_802B2900;
extern volatile f32 lbl_80385B08;

void *fn_12_58E4(s32 arg0, s32 arg1, Vec3 *arg2, s32 arg3, s8 arg4) {
    void *obj;
    s32 id;

    obj = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x1B0);
    if (obj != 0) {
        fn_8002010C(obj, 4U, 0x7A);

        M2C_FIELD(obj, s16 *, 0xC8) = 0x100;
        M2C_FIELD(obj, u32 *, 0xC4) = (u32)&fn_801239BC;
        M2C_FIELD(obj, u32 *, 0x20) = (u32)&fn_12_5CE0;
        M2C_FIELD(obj, u32 *, 0x28) = (u32)&fn_12_5CB4;
        M2C_FIELD(obj, u32 *, 0x2C) = (u32)&fn_12_5EC0;
        M2C_FIELD(obj, s16 *, 0x100) = (s16)0x9000;
        {
            u8 b0 = M2C_FIELD(obj, u8 *, 0xB0);
            M2C_FIELD(obj, u8 *, 0xB0) = (u8)((b0 & 0x7F) | 0x80);
        }
        M2C_FIELD(obj, s32 *, 0xA8) = arg1;
        M2C_FIELD(obj, f32 *, 0xF0) = lbl_12_rodata_254;
        M2C_FIELD(obj, s32 *, 0x34) = -1;
        M2C_FIELD(obj, s8 *, 0x1A0) = arg4;

        if (arg1 == 0x16B1) {
            fn_8001F4C0(obj, 0x190);
            M2C_FIELD(obj, s16 *, 0xE4) = 1;
            M2C_FIELD(obj, u32 *, 0x34) = fn_80067D2C(0x229U, obj, 0U, (void *)((u8 *)obj + 0x40), 0x1801U);
        } else {
            fn_8001F4C0(obj, 0x3C);
            M2C_FIELD(obj, s16 *, 0xE4) = 1;
        }

        M2C_FIELD(obj, f32 *, 0x80) = arg2->x;
        M2C_FIELD(obj, f32 *, 0x84) = arg2->y;
        M2C_FIELD(obj, f32 *, 0x88) = arg2->z;
        M2C_FIELD(obj, s32 *, 0x90) = 0;
        M2C_FIELD(obj, s32 *, 0x94) = 0;
        M2C_FIELD(obj, s32 *, 0x98) = 0;

        id = M2C_FIELD(obj, s32 *, 0xA8);
        if (id >= 0x16AB) {
            goto default_case;
        } else if (id >= 0x16A7) {
            goto caseB;
        } else if (id >= 0x16A4) {
            goto default_case;
        } else if (id >= 0x16A0) {
            goto caseA;
        } else {
            goto default_case;
        }

    caseA:
        M2C_FIELD(obj, f32 *, 0x164) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x168) = lbl_12_rodata_23C;
        M2C_FIELD(obj, f32 *, 0x16C) = lbl_12_rodata_2D4;
        M2C_FIELD(obj, f32 *, 0x170) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x174) = lbl_12_rodata_304;
        M2C_FIELD(obj, f32 *, 0x178) = lbl_12_rodata_308;
        goto after_range;

    caseB:
        M2C_FIELD(obj, f32 *, 0x164) = lbl_12_rodata_23C;
        M2C_FIELD(obj, f32 *, 0x168) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x16C) = lbl_12_rodata_2D4;
        M2C_FIELD(obj, f32 *, 0x170) = lbl_12_rodata_304;
        M2C_FIELD(obj, f32 *, 0x174) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x178) = lbl_12_rodata_308;
        goto after_range;

    default_case:
        M2C_FIELD(obj, f32 *, 0x164) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x168) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x16C) = lbl_12_rodata_2D4;
        M2C_FIELD(obj, f32 *, 0x170) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x174) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x178) = lbl_12_rodata_308;

    after_range:
        M2C_FIELD(obj, f32 *, 0x158) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x15C) = lbl_12_rodata_234;
        M2C_FIELD(obj, f32 *, 0x160) = lbl_12_rodata_234;
        M2C_FIELD(obj, u32 *, 0x17C) = (u32)((u8 *)obj + 0x40);
        M2C_FIELD(obj, f32 *, 0x188) = (f32)fn_80015AFC(3) / lbl_12_rodata_30C;
        M2C_FIELD(obj, f32 *, 0x18C) = lbl_80385B08;
        M2C_FIELD(obj, f32 *, 0x190) = lbl_12_rodata_240;
        M2C_FIELD(obj, u8 *, 0x198) = 0xC8;
        M2C_FIELD(obj, u8 *, 0x199) = 0x7F;
        M2C_FIELD(obj, u8 *, 0x19A) = 0x2F;
        M2C_FIELD(obj, u8 *, 0x19B) = 0xFF;
        M2C_FIELD(obj, u8 *, 0x19C) = 1;

        if (arg3 != 0) {
            if (arg3 & 1) {
                M2C_FIELD(obj, s32 *, 0x94) += 0x8000;
                M2C_FIELD(obj, f32 *, 0x80) *= lbl_12_rodata_250;
                M2C_FIELD(obj, f32 *, 0x160) *= lbl_12_rodata_250;
                M2C_FIELD(obj, f32 *, 0x16C) *= lbl_12_rodata_250;
                M2C_FIELD(obj, f32 *, 0x178) *= lbl_12_rodata_250;
            }
            if (arg3 & 2) {
                M2C_FIELD(obj, s32 *, 0x90) += 0x8000;
            }
            if (arg3 & 4) {
                M2C_FIELD(obj, s32 *, 0x98) += 0x8000;
                M2C_FIELD(obj, f32 *, 0x80) *= lbl_12_rodata_250;
                M2C_FIELD(obj, f32 *, 0x84) *= lbl_12_rodata_250;
            }
        }

        M2C_FIELD(obj, u8 *, 0xAC) = 2;
        fn_80123974((void *)((u8 *)obj + 0x120), (void *)((u8 *)obj + 0x90), (s32)M2C_FIELD(obj, u8 *, 0xAC));
        M2C_FIELD(obj, s32 *, 0x150) = arg0;
        M2C_FIELD(obj, u32 *, 0x154) = M2C_FIELD((void *)arg0, u32 *, 0);

    }
    return obj;
}
