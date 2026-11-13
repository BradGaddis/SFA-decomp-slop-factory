#include "types.h"

extern const f32 lbl_12_rodata_E18;
extern const f32 lbl_12_rodata_E1C;
extern const f32 lbl_12_rodata_E20;
extern const f64 lbl_12_rodata_D60;
extern const f32 lbl_12_rodata_D54[];

extern void fn_80162610(u32);
extern f32 fn_8015EFD0(s32);
extern void fn_8001FD28(void *);
extern void fn_80016D70(s32, void *, const f32 *, f32);
extern void fn_800139B8(void *, void *, s32, s32);
extern void fn_800134B4(void *, void *, void *);
extern void fn_8015D214(void *);
extern void fn_80162250(s32, s32, f32, f32);
extern f32 fn_8015F068(s16);
extern void fn_8001FCF0(void *);

typedef struct {
    u8 pad0[0x40];
    u8 obj040[0x104];
    u8 f144[0x30];
    u8 f174[0xC];
    f32 f180;
    f32 f184;
    u8 pad1[0xA];
    s16 k192;
    u8 pad2[0x10];
    u32 f1a4;
    u8 pad3[0xC];
    s16 k1b4[4];
} S;

void fn_12_212F0(S *self)
{
    f64 sp48;
    f64 sp40;
    u8 sp10[0x30];
    s16 sp8[3];
    s32 i;
    s32 mask;
    S *p;
    f32 f0;
    f32 f1;

    fn_80162610(1);
    sp8[0] = 0;
    sp8[1] = 0;
    f1 = fn_8015EFD0(((s32) self->f1a4 >> 3) - 0x800);
    f0 = lbl_12_rodata_E18 * f1;
    sp8[2] = (s16) (s32) f0;
    fn_8001FD28(self);
    fn_80016D70(0x1660, self->f144, lbl_12_rodata_D54, lbl_12_rodata_D54[0]);
    fn_800139B8(sp10, self->f174, 0, 0);
    fn_800134B4(sp10, sp10, self->f144);
    fn_80016D70(0x1665, sp10, lbl_12_rodata_D54, lbl_12_rodata_D54[0]);
    fn_8015D214(self->obj040);
    fn_80162250(0x1661, 0x1662, self->f180, lbl_12_rodata_D54[0]);
    fn_80162250(0x1663, 0x1664, self->f184, lbl_12_rodata_D54[0]);
    if (self->k192 != 7) {
        mask = 0;
        p = self;
        for (i = 0; i < 4; i++) {
            sp8[2] = (s16) mask;
            sp8[0] = 0;
            sp8[1] = 0;
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            f1 = fn_8015F068(*(s16 *)((u8 *) p + 0x1B4));
            if (self->k192 <= 1) {
                sp8[2] = (s16) (s32) (lbl_12_rodata_E1C * f1 + (f32) sp8[2]);
            } else {
                sp8[2] = (s16) (s32) (lbl_12_rodata_E20 * f1 + (f32) sp8[2]);
            }
            fn_800139B8(sp10, sp8, 0, 0);
            fn_800134B4(sp10, sp10, self->f144);
            fn_80016D70(0x1666, sp10, lbl_12_rodata_D54, lbl_12_rodata_D54[0]);
            mask += 0x4000;
            p = (S *)((u8 *) p + 2);
        }
    }
    fn_8001FCF0(self);
}
