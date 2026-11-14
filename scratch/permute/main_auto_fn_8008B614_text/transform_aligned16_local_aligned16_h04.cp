typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;

typedef struct {
    s16 h00;
    s16 h02;
    s16 __attribute__((aligned(16))) h04;
    u8 pad0[0x08 - 0x06];
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
} Delta;

typedef struct {
    u8 pad0[0x38];
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad1[0xD4 - 0x5C];
    f32 d4;
    f32 d8;
    f32 dc;
    f32 e0;
    u8 pad2[0x104 - 0xE4];
    u8 r104[0x18];
    s16 h11C;
    s16 h11E;
    s16 h120;
} Self;

extern const f32 lbl_8038850C;
extern f32 lbl_80385B00;

extern "C" void fn_800139B8(u32, u32, s32, u32);

extern "C" void fn_8008B614(Self *self, Delta *d) {
    s16 a, b, c;
    f32 t;

    if (self == 0) {
        return;
    }
    if (d->f3C > lbl_8038850C) {
    if (lbl_80385B00 < d->f3C) {
        t = lbl_80385B00 * __fres(d->f3C);
        a = d->h00 - self->h11C;
  c = d->h04 - self->h120;
         b = d->h02 - self->h11E;
        self->h11C += (s32)((f32)a * t);
        self->h11E += (s32)((f32)b * t);
        self->h120 += (s32)((f32)t * c);
        fn_800139B8((u32)((u8 *)self + 0x60), (u32)((u8 *)self + 0x11C), 0,
                    (u32)((u8 *)self + 0x104));
        self->f38 = self->f38 + (d->f08 - self->f38) * t;
        self->f3C = self->f3C + (d->f0C - self->f3C) * t;
        self->f40 = self->f40 + (d->f10 - self->f40) * t;
        self->f44 = self->f44 + (d->f14 - self->f44) * t;
        self->f48 = self->f48 + (d->f18 - self->f48) * t;
        self->f4C = self->f4C + (d->f1C - self->f4C) * t;
        self->f50 = self->f50 + (d->f20 - self->f50) * t;
        self->f54 = self->f54 + (d->f24 - self->f54) * t;
        self->f58 = self->f58 + (d->f28 - self->f58) * t;
        self->d4 = t * (d->f2C - self->d4) + self->d4;
        self->d8 = t * (d->f30 - self->d8) + self->d8;
        self->dc = t * (d->f34 - self->dc) + self->dc;
        self->e0 = t * (d->f38 - self->e0) + self->e0;
        d->f3C = d->f3C - lbl_80385B00;
    } else {
        self->f38 = d->f08;
        self->f3C = d->f0C;
        self->f40 = d->f10;
        self->f44 = d->f14;
        self->f48 = d->f18;
        self->f4C = d->f1C;
        self->f50 = d->f20;
        self->f54 = d->f24;
        self->f58 = d->f28;
        fn_800139B8((u32)((u8 *)self + 0x60), (u32)d, 0, 0);
        self->d4 = d->f2C;
        self->d8 = d->f30;
        self->dc = d->f34;
        self->e0 = d->f38;
        d->f3C = lbl_8038850C;
    }
    }
}
