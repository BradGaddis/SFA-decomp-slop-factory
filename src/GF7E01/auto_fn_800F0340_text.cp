#include "types.h"

extern "C" u32 fn_800D1780(u32, u32, u32, u32, u32, u32);
extern "C" void fn_800D1FE0(void *, s32);
extern "C" void fn_800D235C(void *, f32);
extern "C" void fn_800D23DC(void *, f32);
extern "C" u32 fn_800D38E4(void *);
extern "C" void fn_800D3CE8(void *, f32);

extern "C" u8 lbl_802A3050[];
extern "C" u8 lbl_803854E8;
extern "C" f32 lbl_80385644;
extern "C" f32 lbl_80385648;
extern "C" f32 lbl_803861BC;
extern "C" f32 lbl_80389940;
extern "C" f32 lbl_80389944;
extern "C" f32 lbl_80389948;
extern "C" f32 lbl_8038994C;
extern "C" f32 lbl_80389954;
extern "C" f32 lbl_80389968;
extern "C" f32 lbl_8038996C;
extern "C" f32 lbl_80389970;
extern "C" f32 lbl_80389974;
extern "C" f32 lbl_80389978;
extern "C" f32 lbl_8038997C;

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    u32 x;
    u32 y;
} W2;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

class CObj {
public:
    virtual void v0();
    virtual u32 v1();

    void *f04;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 pad0C[4];
    f32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[0x194];
    u32 f1B4;
    u32 f1B8;
    u32 f1BC;
    u32 f1C0;
    f32 f1C4;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
    f32 f1D4;
    f32 f1D8;
    f32 f1DC;
    f32 f1E0;
    f32 f1E4;
    f32 f1E8;
    f32 f1EC;
    f32 f1F0;
};

extern "C" void fn_800F0340(CObj *self, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 f31;
    f32 ratio;
    f32 f0;
    f32 f1;
    f32 f3;
    f32 f4;
    f32 f5;
    s32 n;
    s32 i;
    s32 temp_r30;
    u8 *p;
    u8 *base;
    void *q;
    W2 sp38;
    W2 sp30;
    W2 sp28;
    W2 sp20;
    W2 sp18;
    W2 sp10;
    W2 sp8;

    f31 = lbl_803861BC;
    self->f10 = self->f10 + f31;
    if (fn_800D38E4(self->f04) != 0 || self->f10 > lbl_80385648) {
        self->f10 = lbl_80389944;
    }
    if (self->v1() == 0) {
        return;
    }
    self->f08 = 0xFF;
    self->f09 = 0x32;
    self->f0A = 0;
    self->f0B = 0xFF;
    f1 = self->f10;
    if (f1 <= lbl_80385644) {
        self->f0B = 0xFF;
    } else {
        f0 = (f1 - lbl_80385644) / (lbl_80385648 - lbl_80385644);
        self->f0B = (u8)(s32)(lbl_80389968 - lbl_80389968 * f0);
    }
    fn_800D3CE8(self->f04, *(f32 *)((u8 *)self->f04 + 0xE8));
    self->f1C = lbl_80389954 - self->f10 * (lbl_80389954 / lbl_80385648);
    self->f18 = self->f1C * f31 + self->f18;
    f1 = lbl_80389948;
    while (self->f18 >= f1) {
        self->f18 = self->f18 - f1;
    }
    if (self->f10 > lbl_8038994C) {
        f3 = ((self->f10 - lbl_8038994C) / (lbl_80385648 - lbl_8038994C)) * lbl_8038996C;
        p = (u8 *)self;
        for (i = 0; i < self->f14; i++) {
            f4 = (f32)i / (f32)(self->f14 - 1);
            if (f4 > f3) {
                f0 = lbl_8038994C;
            } else {
                f0 = f3 - lbl_80389970;
                if (f4 > f0) {
                    f0 = (f4 - f0) / lbl_80389970;
                } else {
                    f0 = lbl_80389940;
                }
            }
            *(f32 *)(p + 0x2C) = f0;
            p += 0x14;
        }
    }
    base = (u8 *)self->f04;
    {
        s32 off = *(u8 *)(*(u32 *)(base + 0x6C) + 8);
        Vec3 m = *(Vec3 *)(base + 0x6C + off);
        f5 = lbl_80389940;
        f3 = *(f32 *)(base + 0xE8);
        self->f1C4 = f3;
        self->f1C8 = f5;
        self->f1CC = f5;
        self->f1D0 = f5;
        self->f1D4 = f3;
        self->f1D8 = f5;
        self->f1DC = f5;
        self->f1E0 = f5;
        self->f1E4 = f3;
        self->f1E8 = m.x;
        self->f1EC = m.y;
        self->f1F0 = m.z;
    }
    temp_r30 = (s32)(((f32)(u8)lbl_803854E8 / lbl_80389974) *
                     (f32)*(s16 *)(lbl_802A3050 + 0x39E));
    f5 = self->f10;
    if (f5 > lbl_80385644) {
        f5 = lbl_80385644;
    }
    f31 = lbl_8038997C * (f5 / lbl_80385644) + lbl_80389978;
    sp38.x = self->f1BC;
    sp38.y = self->f1C0;
    fn_800D1780((u32)&sp38, 0xFF, 0x8C, 0x3C, self->f0B, 0xFFFFFFFF);
    sp30.x = self->f1B4;
    sp30.y = self->f1B8;
    fn_800D23DC(&sp30, *(f32 *)((u8 *)self->f04 + 0x60));
    sp28.x = self->f1BC;
    sp28.y = self->f1C0;
    fn_800D23DC(&sp28, *(f32 *)((u8 *)self->f04 + 0x60));
    sp20.x = self->f1B4;
    sp20.y = self->f1B8;
    fn_800D235C(&sp20, f31);
    sp18.x = self->f1BC;
    sp18.y = self->f1C0;
    fn_800D235C(&sp18, f31);
    sp10.x = self->f1B4;
    sp10.y = self->f1B8;
    fn_800D1FE0(&sp10, temp_r30);
    sp8.x = self->f1BC;
    sp8.y = self->f1C0;
    fn_800D1FE0(&sp8, temp_r30);
}
