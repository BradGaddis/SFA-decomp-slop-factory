#include "types.h"

u8 *fn_8001DBB8(s32);
void fn_80013160(f32 *, f32 *, u8 *);
void fn_800139B8(void *, void *, s32, void *);
void fn_800134B4(void *, void *, void *);
void fn_80011CCC(void *, void *);
void fn_800679D4(s32);
void fn_80067A14(s32);
__declspec(section ".data") extern M2C_UNK lbl_80234558;
extern f32 lbl_80385B00;
extern f32 lbl_80388780;
extern const f32 lbl_80388788;
extern f32 lbl_8038878C;

#define F(off, type) (*(type *)((u8 *)arg0 + (off)))

void fn_80098028(u8 *arg0) {
    u16 s0;
    M2C_UNK sp14;
    f32 sp[3];
    u8 *p;
    u8 *tbl;
    u8 *t;
    f32 f6;
    f32 t1;
    s16 vb;
    s16 va;

    tbl = (u8 *)&lbl_80234558 + F(0xE0, s16) * 0x54;
    /* add `extern f32 fn_8001DBB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_8001DBB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    p = fn_8001DBB8(0);
    if (p != 0) {
        sp[0] = *(f32 *)(p + 0x13C) - F(0x15C, f32);
        sp[1] = *(f32 *)(p + 0x140) - F(0x160, f32);
        sp[2] = *(f32 *)(p + 0x144) - F(0x164, f32);
        fn_80013160(sp, sp, arg0 + 0x138);
        if (F(0xE4, s16) == 0 && (*(s16 *)(tbl + 0x4C) & 2) == 0) {
            if (__fabs(sp[0]) < *(f32 *)(tbl + 0x34) && __fabs(sp[1]) < *(f32 *)(tbl + 0x38) && __fabs(sp[2]) < *(f32 *)(tbl + 0x3C)) {
                F(0xE4, s16) = 1;
            }
        } else if ((*(s16 *)(tbl + 0x4C) & 1) == 0) {
            if (__fabs(sp[0]) > *(f32 *)(tbl + 0x40) || __fabs(sp[1]) > *(f32 *)(tbl + 0x44) || __fabs(sp[2]) > *(f32 *)(tbl + 0x48)) {
                F(0xE4, s16) = 0;
            }
        }
    }
  t = tbl + F(0xE4, s16) * 0xC;
     f6 = F(0xEC, f32);
    sp[0] = *(f32 *)(t + 4) - f6;
    sp[1] = *(f32 *)(t + 8) - F(0xF0, f32);
    sp[2] = *(f32 *)(t + 0xC) - F(0xF4, f32);
    F(0xEC, f32) = sp[0] * (lbl_80388788 * lbl_80385B00) + f6;
    F(0xF0, f32) = sp[1] * (lbl_80388788 * lbl_80385B00) + F(0xF0, f32);
    F(0xF4, f32) = sp[2] * (lbl_80388788 * lbl_80385B00) + F(0xF4, f32);
    t = tbl + F(0xE4, s16) * 0xC;
    va = F(0xFA, s16);
    F(0xF8, s16) = (s16)((*(f32 *)(t + 0x1C) - (f32)F(0xF8, s16)) * (lbl_80388788 * lbl_80385B00) + (f32)F(0xF8, s16));
    vb = F(0xFC, s16);
    F(0xFA, s16) = (s16)((*(f32 *)(t + 0x20) - (f32)va) * (lbl_80388788 * lbl_80385B00) + (f32)F(0xFA, s16));
    F(0xFC, s16) = (s16)((*(f32 *)(t + 0x24) - (f32)vb) * (lbl_80388788 * lbl_80385B00) + (f32)F(0xFC, s16));
    fn_800139B8(&sp14, arg0 + 0xF8, 4, arg0 + 0xEC);
    fn_800134B4(arg0 + 0x108, &sp14, arg0 + 0x138);
    fn_80011CCC(arg0 + 0x40, arg0 + 0x108);
    if (*(s16 *)(tbl + 0x4C) & 4) {
        t1 = F(0x100, f32);
        F(0x100, f32) = lbl_80385B00 * (lbl_8038878C * ((lbl_80388780 - (f32)F(0xE4, s16)) - t1)) + t1;
        if (F(0xE4, s16) == 0) {
            fn_800679D4(F(0xE2, s16));
        } else {
            fn_80067A14(F(0xE2, s16));
        }
    } else {
        F(0x100, f32) = lbl_80388780;
        fn_800679D4(F(0xE2, s16));
    }
}
