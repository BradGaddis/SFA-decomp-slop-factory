#include "types.h"

typedef struct UnkStruct UnkStruct;
struct UnkStruct {
    u8 pad00[0x80];
    f32 x80;
    f32 x84;
    f32 x88;
    f32 x8C;
    f32 x90;
    f32 x94;
    s32 x98;
    u8 pad9C[0xDE - 0x9C];
    s16 xDE;
    u8 padE0[0xE2 - 0xE0];
    u16 xE2;
    u8 padE4[0x100 - 0xE4];
    f32 x100;
    f32 x104;
    f32 x108;
    u8 pad10C[0x110 - 0x10C];
    f32 x110;
    f32 x114;
    f32 x118;
    f32 x11C;
    f32 x120;
    u8 pad124[0x130 - 0x124];
    f32 x130;
    f32 x134;
    f32 x138;
    u8 pad13C[0x140 - 0x13C];
    f32 x140;
    f32 x144;
    f32 x148;
    u8 pad14C[0x1B0 - 0x14C];
    f32 x1B0;
};

typedef struct UnkHead UnkHead;
struct UnkHead {
    u32 x0;
    u32 x4;
};

extern u32 lbl_13_bss_450[];
extern f32 lbl_13_rodata_204[];
extern f32 lbl_13_rodata_218[];
extern f32 lbl_13_rodata_21C[];
extern f32 lbl_13_rodata_220[];
extern f32 lbl_13_rodata_224[];
extern f32 lbl_13_rodata_228[];
extern f32 lbl_13_rodata_22C[];
extern f32 lbl_802A2B50[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08[];

void fn_8003CFD0(void *a, void *b);
void fn_8003CE84(void *a, void *b);
void fn_8015E8A8(void *dst, void *a, void *b);
void fn_8015EA1C(void *out, void *in);
void fn_8015E904(void *a, void *b);
void fn_8015E8DC(void *a, void *b, f32 s);
void fn_8015E874(void *a, void *b, void *c);
s32 fn_8002731C(void *a, s32 b);
void fn_800319F0(void *a, void *b, void *c);
s32 fn_800203E4(s32 n);
f32 fn_8015EFD0(s32 n);
f32 fn_8015F068(s32 n);
void fn_8015D214(void *a);
f32 fn_8015ECE4(void *a);
void fn_800D335C(void *a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g, s32 h, f32 i);
void fn_8009145C(s32 a, void *b, s32 c, s32 d, f32 e, f32 f);
void fn_800FE83C(s32 a, s32 b, f32 c, f32 d, f32 e);

void fn_13_32B8(UnkStruct * __restrict arg0) {
    UnkStruct *self = arg0;
    f32 sp30[3] __attribute__((aligned(16)));
    f32 sp20[3];
    f32 sp10[4];
    UnkHead *p;
    UnkHead *var31;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f30;
    f32 f31;
    s32 r29;

    p = (UnkHead *) lbl_13_bss_450[0];
    if (p != NULL && p->x0 == lbl_13_bss_450[1]) {
        var31 = p;
    } else {
        var31 = NULL;
    }

    if (var31 == NULL) {
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }

    self->x98 = self->x98 + 0x789;

    if (self->x11C > lbl_13_rodata_204[0] && var31 != NULL) {
        fn_8015E8A8(sp30, (u8 *) var31 + 0x80, &self->x130);
        f1 = fn_8015ECE4(sp30);
        f2 = self->x1B0;
        if (f1 <= f2) {
            f0 = lbl_13_rodata_218[0];
            if (f2 <= f0) {
                self->x100 = lbl_802A2B50[0];
                self->x104 = lbl_802A2B50[1];
                self->x108 = lbl_802A2B50[2];
            } else {
                self->x1B0 = f2 - f0;
                f30 = -self->x1B0;
                r29 = fn_800203E4(0xFFF) << 4;
                f31 = (lbl_13_rodata_21C[0] * f30 * (f32) fn_800203E4(0x3E8)) / lbl_13_rodata_220[0];
                self->x100 = f31 * fn_8015EFD0(r29);
                self->x104 = lbl_13_rodata_224[0] * (f31 * fn_8015F068(r29));
                self->x108 = f30;
            }
        }
        fn_8015D214((u8 *) var31 + 0x40);
        fn_8015EA1C(sp30, &self->x100);
        f0 = sp30[0];
        self->x110 = f0;
        f0 = sp30[1];
        self->x114 = f0;
        f0 = sp30[2];
        self->x118 = f0;
        fn_8015E8A8(sp30, sp30, &self->x130);
        f1 = fn_8015ECE4(sp30);
        if (f1 >= lbl_13_rodata_228[0]) {
            fn_8015E904(sp30, sp30);
            fn_8015E8A8(sp20, sp30, &self->x140);
            f1 = fn_8015ECE4(sp20);
            if (f1 < lbl_13_rodata_22C[0]) {
                f0 = sp30[0];
                self->x140 = f0;
                f0 = sp30[1];
                self->x144 = f0;
                f0 = sp30[2];
                self->x148 = f0;
            } else {
                f0 = self->x120 * lbl_80385B08[0];
                fn_8015E8DC(sp20, sp20, f0 / f1);
                fn_8015E874(&self->x140, &self->x140, sp20);
                fn_8015E904(&self->x140, &self->x140);
            }
        }
        self->x11C = self->x11C - lbl_80385B08[0];
    } else {
        self->x11C = lbl_13_rodata_204[0];
    }

    if (fn_8002731C(&self->x130, 0) > 0) {
        fn_8003CE84(lbl_802B2900, self);
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }

    self->x80 = self->x130;
    self->x84 = self->x134;
    self->x88 = self->x138;
    fn_800319F0(&self->x90, &self->x94, &self->x140);

    if (self->xE2 != 0) {
        if (self->xDE <= 0) {
            fn_800D335C(sp10, 0, 0, 0x18, &self->x80, 0, 0, 1, lbl_13_rodata_228[0]);
            fn_8009145C(0x38, &self->x80, 0, 0, lbl_13_rodata_228[0], lbl_13_rodata_204[0]);
            fn_8003CE84(lbl_802B2900, self);
            fn_8003CFD0(lbl_802B2900, self);
            return;
        }
        fn_8009145C(0x36, &self->x80, 0, 0, lbl_13_rodata_228[0], lbl_13_rodata_204[0]);
        self->xE2 = 0;
    }

    fn_800FE83C(0, 2, self->x80, self->x84, self->x88);
}
