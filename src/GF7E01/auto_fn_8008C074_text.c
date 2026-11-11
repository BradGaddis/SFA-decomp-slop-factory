#include "types.h"

extern u8 *lbl_80385EEC;
extern const f32 lbl_8038850C;
extern const f32 lbl_80388530;
extern char lbl_8020B394[];
extern char lbl_8020B3A4[];
__declspec(section ".sdata") extern char lbl_80388534[];

void fn_8001747C(const char *fmt, ...);
void fn_8008B614(void *a, void *b);

void fn_8008C074(s16 *arg0, s32 *arg1, f32 *arg2, f32 *arg3, f32 f1) {
    u8 *g;
    u8 *h;
    u8 *d;

    g = lbl_80385EEC;
    if (g != NULL) {
        h = *(u8 **)(g + 0x3C);
        if (h != NULL) {
            d = g + 0x84;
            if (arg0 != NULL) {
                *(s16 *)(d + 0x0) = *(s16 *)((u8 *)arg0 + 0x0);
                *(s16 *)(d + 0x2) = *(s16 *)((u8 *)arg0 + 0x2);
                *(s16 *)(d + 0x4) = *(s16 *)((u8 *)arg0 + 0x4);
            } else {
                *(s16 *)(d + 0x0) = *(s16 *)(h + 0x11C);
                *(s16 *)(d + 0x2) = *(s16 *)(h + 0x11E);
                *(s16 *)(d + 0x4) = *(s16 *)(h + 0x120);
            }
            if (arg1 != NULL) {
                *(s32 *)(d + 0x8) = *(s32 *)((u8 *)arg1 + 0x0);
                *(s32 *)(d + 0xC) = *(s32 *)((u8 *)arg1 + 0x4);
                *(s32 *)(d + 0x10) = *(s32 *)((u8 *)arg1 + 0x8);
                *(s32 *)(d + 0x14) = *(s32 *)((u8 *)arg1 + 0xC);
                *(s32 *)(d + 0x18) = *(s32 *)((u8 *)arg1 + 0x10);
                *(s32 *)(d + 0x1C) = *(s32 *)((u8 *)arg1 + 0x14);
            } else {
                *(s32 *)(d + 0x8) = *(s32 *)(h + 0x38);
                *(s32 *)(d + 0xC) = *(s32 *)(h + 0x3C);
                *(s32 *)(d + 0x10) = *(s32 *)(h + 0x40);
                *(s32 *)(d + 0x14) = *(s32 *)(h + 0x44);
                *(s32 *)(d + 0x18) = *(s32 *)(h + 0x48);
                *(s32 *)(d + 0x1C) = *(s32 *)(h + 0x4C);
            }
            if (arg2 != NULL) {
                *(f32 *)(d + 0x20) = *(f32 *)((u8 *)arg2 + 0x0);
                *(f32 *)(d + 0x24) = *(f32 *)((u8 *)arg2 + 0x4);
                *(f32 *)(d + 0x28) = *(f32 *)((u8 *)arg2 + 0x8);
            } else {
                *(f32 *)(d + 0x20) = *(f32 *)(h + 0x50);
                *(f32 *)(d + 0x24) = *(f32 *)(h + 0x54);
                *(f32 *)(d + 0x28) = *(f32 *)(h + 0x58);
            }
            if (arg3 != NULL) {
                *(f32 *)(d + 0x2C) = *(f32 *)((u8 *)arg3 + 0x0);
                *(f32 *)(d + 0x30) = *(f32 *)((u8 *)arg3 + 0x4);
                *(f32 *)(d + 0x34) = *(f32 *)((u8 *)arg3 + 0x8);
                *(f32 *)(d + 0x38) = *(f32 *)((u8 *)arg3 + 0xC);
            } else {
                *(f32 *)(d + 0x2C) = *(f32 *)(h + 0xD4);
                *(f32 *)(d + 0x30) = *(f32 *)(h + 0xD8);
                *(f32 *)(d + 0x34) = *(f32 *)(h + 0xDC);
                *(f32 *)(d + 0x38) = *(f32 *)(h + 0xE0);
            }
            *(f32 *)(d + 0x3C) = f1;
            if (f1 <= lbl_8038850C) {
                *(f32 *)(d + 0x3C) = lbl_80388530;
                fn_8008B614(h, d);
            }
            fn_8001747C(lbl_8020B394);
        } else {
            fn_8001747C(lbl_80388534);
        }
    } else {
        fn_8001747C(lbl_8020B3A4);
    }
}
