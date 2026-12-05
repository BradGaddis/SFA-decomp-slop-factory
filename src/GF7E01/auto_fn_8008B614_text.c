typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern const f32 lbl_8038850C;
extern f32 lbl_80385B00;
extern f32 __fres(f32);
void fn_800139B8(u32, u32, s32, u32);

void fn_8008B614(u8 *self, u8 *d) {
    s16 a, b, c;
    f32 t;
    f32 s0;
    f32 p0,p1,p2,p3,p4,p5,p6,p7,p8;
    if (self == 0) return;
    if (*(f32 *)(d + 0x3C) > lbl_8038850C) {
    if (lbl_80385B00 < *(f32 *)(d + 0x3C)) {
        t = lbl_80385B00 * __fres(*(f32 *)(d + 0x3C));
        a = *(s16 *)(d + 0x00) - *(s16 *)(self + 0x11C);
        b = *(s16 *)(d + 0x02) - *(s16 *)(self + 0x11E);
        c = *(s16 *)(d + 0x04) - *(s16 *)(self + 0x120);
        *(s16 *)(self + 0x11C) = *(s16 *)(self + 0x11C) + (s32)((f32)a * t);
        *(s16 *)(self + 0x11E) = *(s16 *)(self + 0x11E) + (s32)((f32)b * t);
        *(s16 *)(self + 0x120) = *(s16 *)(self + 0x120) + (s32)((f32)c * t);
        fn_800139B8((u32)(self + 0x60), (u32)(self + 0x11C), 0, (u32)(self + 0x104));
        s0 = *(f32 *)(self + 0x38);
        p0 = (*(f32 *)(d + 0x08) - *(f32 *)(self + 0x38)) * t;
        p1 = (*(f32 *)(d + 0x0C) - *(f32 *)(self + 0x3C)) * t;
        p2 = (*(f32 *)(d + 0x10) - *(f32 *)(self + 0x40)) * t;
        *(f32 *)(self + 0x38) = s0 + p0;
        *(f32 *)(self + 0x3C) = *(f32 *)(self + 0x3C) + p1;
        *(f32 *)(self + 0x40) = *(f32 *)(self + 0x40) + p2;
        s0 = *(f32 *)(self + 0x44);
        p3 = (*(f32 *)(d + 0x14) - *(f32 *)(self + 0x44)) * t;
        p4 = (*(f32 *)(d + 0x18) - *(f32 *)(self + 0x48)) * t;
        p5 = (*(f32 *)(d + 0x1C) - *(f32 *)(self + 0x4C)) * t;
        *(f32 *)(self + 0x44) = s0 + p3;
        *(f32 *)(self + 0x48) = *(f32 *)(self + 0x48) + p4;
        *(f32 *)(self + 0x4C) = *(f32 *)(self + 0x4C) + p5;
        s0 = *(f32 *)(self + 0x50);
        p6 = (*(f32 *)(d + 0x20) - *(f32 *)(self + 0x50)) * t;
        p7 = (*(f32 *)(d + 0x24) - *(f32 *)(self + 0x54)) * t;
        p8 = (*(f32 *)(d + 0x28) - *(f32 *)(self + 0x58)) * t;
        *(f32 *)(self + 0x50) = s0 + p6;
        *(f32 *)(self + 0x54) = *(f32 *)(self + 0x54) + p7;
        *(f32 *)(self + 0x58) = *(f32 *)(self + 0x58) + p8;
        *(f32 *)(self + 0xD4) = t * (*(f32 *)(d + 0x2C) - *(f32 *)(self + 0xD4)) + *(f32 *)(self + 0xD4);
        *(f32 *)(self + 0xD8) = t * (*(f32 *)(d + 0x30) - *(f32 *)(self + 0xD8)) + *(f32 *)(self + 0xD8);
        *(f32 *)(self + 0xDC) = t * (*(f32 *)(d + 0x34) - *(f32 *)(self + 0xDC)) + *(f32 *)(self + 0xDC);
        *(f32 *)(self + 0xE0) = t * (*(f32 *)(d + 0x38) - *(f32 *)(self + 0xE0)) + *(f32 *)(self + 0xE0);
        *(f32 *)(d + 0x3C) = *(f32 *)(d + 0x3C) - lbl_80385B00;
    } else {
        *(f32 *)(self + 0x38) = *(f32 *)(d + 0x08);
        *(f32 *)(self + 0x3C) = *(f32 *)(d + 0x0C);
        *(f32 *)(self + 0x40) = *(f32 *)(d + 0x10);
        *(f32 *)(self + 0x44) = *(f32 *)(d + 0x14);
        *(f32 *)(self + 0x48) = *(f32 *)(d + 0x18);
        *(f32 *)(self + 0x4C) = *(f32 *)(d + 0x1C);
        *(f32 *)(self + 0x50) = *(f32 *)(d + 0x20);
        *(f32 *)(self + 0x54) = *(f32 *)(d + 0x24);
        *(f32 *)(self + 0x58) = *(f32 *)(d + 0x28);
        fn_800139B8((u32)(self + 0x60), (u32)d, 0, 0);
        *(f32 *)(self + 0xD4) = *(f32 *)(d + 0x2C);
        *(f32 *)(self + 0xD8) = *(f32 *)(d + 0x30);
        *(f32 *)(self + 0xDC) = *(f32 *)(d + 0x34);
        *(f32 *)(self + 0xE0) = *(f32 *)(d + 0x38);
        *(f32 *)(d + 0x3C) = lbl_8038850C;
    }
    }
}
