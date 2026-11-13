#include "types.h"

typedef struct {
    u8 pad0[0x40];
    u8 unk40[0x68];
    s32 unkA8;
    u8 padac[0x120 - 0xac];
    u8 unk120[0x18];
    u8 unk138[0x18];
    f32 unk150;
    u8 pad154[0x160 - 0x154];
    f32 unk160;
} Obj;

extern const f32 lbl_11_rodata_6C8[];
extern const f32 lbl_11_rodata_6CC[];
extern const f32 lbl_11_rodata_6D0[];
extern const f32 lbl_11_rodata_6D4[];
extern void fn_80019BE0(Obj *a);
extern void fn_80019A1C(s32 a);
extern void fn_80019C50(void *a);
extern void fn_80019808(s32 a, void *b, void *c);
extern void fn_8003D6F0(Obj *a);
extern f32 fn_80070990(s32 a, void *b, f32 *c, f32 d);
extern void fn_8015D214(void *a);
extern void fn_801621B0(s32 a, f32 b);
extern void fn_8016106C(s32 a, s32 b);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

void fn_11_4E58(Obj * __restrict a) {
    Obj *self = a;
    f32 f;
    f32 z;

    fn_80019BE0(self);
    fn_80019A1C(0);
    self->unk150 = lbl_11_rodata_6D0[0] * self->unk160 + lbl_11_rodata_6CC[0];
    if (self->unk150 > lbl_11_rodata_6D4[0]) {
        self->unk150 = lbl_11_rodata_6D4[0];
    }
    fn_80019C50((u8 *)self + 0x150);
    fn_80019808(0, (u8 *)self + 0x138, (u8 *)self + 0x120);
    fn_8003D6F0(self);
    if (self->unkA8 == 0x1c48) {
        z = lbl_11_rodata_6CC[0];
        f = fn_80070990(0x1b0d, self->unk40, (f32 *)lbl_11_rodata_6CC, z);
        if (f > lbl_11_rodata_6C8[0]) {
            fn_8015D214(self->unk40);
            fn_801621B0(0x1b0d, f);
        }
        fn_8016106C(0x1c3e, 3);
        z = lbl_11_rodata_6CC[0];
        f = fn_80070990(0x1c3e, self->unk40, (f32 *)lbl_11_rodata_6CC, z);
        if (f > lbl_11_rodata_6C8[0]) {
            fn_8015D214(self->unk40);
            fn_801621B0(0x1c3e, f);
        }
    }
    fn_800198B8();
    fn_80019B90();
}
