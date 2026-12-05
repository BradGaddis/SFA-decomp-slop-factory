#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCB08;
extern const f32 lbl_8038AEE0;
extern const f32 lbl_8038AEE4;
extern void fn_80142CA4(s32, s32);

void fn_80181324(u32 arg0) {
    u8 *t;
    s32 b;
    s32 flag;
    s32 x;
    s32 v;

    *(s32 *) (arg0 + 4) = 0;
    t = (u8 *) &lbl_802FCB08 + *(s32 *) (arg0 + 0x38) * 0xC;
    b = *(s32 *) (arg0 + 0x10);
    *(s32 *) (arg0 + 0x10) = *(u16 *) t;
    *(s32 *) (arg0 + 0x14) = ~*(s32 *) (arg0 + 0x10);
    *(s32 *) (arg0 + 8) = *(s32 *) (arg0 + 0x10) & (*(s32 *) (arg0 + 0x10) ^ b);
    *(s32 *) (arg0 + 0xC) = *(s32 *) (arg0 + 0x14) & (*(s32 *) (arg0 + 0x10) ^ b);

    x = (s8) t[4];
    if (x < -0x4A) {
        v = -0x100;
    } else if (x >= 0x4A) {
        v = 0xFF;
    } else {
        v = (x << 8) / 74;
    }
    *(u16 *) (arg0 + 0x18) = (u16) v;

    x = (s8) t[5];
    if (x < -0x4A) {
        v = -0x100;
    } else if (x >= 0x4A) {
        v = 0xFF;
    } else {
        v = (x << 8) / 74;
    }
    *(u16 *) (arg0 + 0x1A) = (u16) v;

    x = (s8) t[2];
    if (x < -0x57) {
        v = -0x100;
    } else if (x >= 0x57) {
        v = 0xFF;
    } else {
        v = (x << 8) / 87;
    }
    *(u16 *) (arg0 + 0x1C) = (u16) v;

    x = (s8) t[3];
    if (x < -0x57) {
        v = -0x100;
    } else if (x >= 0x57) {
        v = 0xFF;
    } else {
        v = (x << 8) / 87;
    }
    *(u16 *) (arg0 + 0x1E) = (u16) v;

    x = t[6];
    if (x < 0x1E) {
        v = 0;
    } else if (x >= 0xB4) {
        v = 0xFF;
    } else {
        v = ((x - 0x1E) << 8) / 150;
    }
    *(u16 *) (arg0 + 0x30) = (u16) v;

    x = t[7];
    if (x < 0x1E) {
        v = 0;
    } else if (x >= 0xB4) {
        v = 0xFF;
    } else {
        v = ((x - 0x1E) << 8) / 150;
    }
    *(u16 *) (arg0 + 0x32) = (u16) v;

    flag = 0;
    if (*(f32 *) (arg0 + 0x3C) < lbl_8038AEE0) {
        *(f32 *) (arg0 + 0x40) = lbl_8038AEE0;
        *(f32 *) (arg0 + 0x3C) = lbl_8038AEE0;
        fn_80142CA4(*(s32 *) (arg0 + 0x38), 2);
    } else if (*(f32 *) (arg0 + 0x3C) > lbl_8038AEE0) {
        *(f32 *) (arg0 + 0x40) = *(f32 *) (arg0 + 0x40) + *(f32 *) (arg0 + 0x3C);
        if (*(f32 *) (arg0 + 0x40) >= lbl_8038AEE4) {
            *(f32 *) (arg0 + 0x40) = *(f32 *) (arg0 + 0x40) - lbl_8038AEE4;
            flag = 1;
        }
    }

    if (*(u32 *) (arg0 + 0x44) != (u32) flag) {
        fn_80142CA4(*(s32 *) (arg0 + 0x38), flag);
        *(u32 *) (arg0 + 0x44) = (u32) flag;
    }
}
