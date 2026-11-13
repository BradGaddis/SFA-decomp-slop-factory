#include "types.h"

extern u8 lbl_8036C3D8[];
extern u8 lbl_8021A3C0[];
extern u8 lbl_8021A538[];
extern void fn_801AA4F8();
extern void fn_801DF584();
extern void fn_801B0C68();
extern void fn_801DB128();
extern void fn_801CDC98();
extern u32 *fn_801DB734();
extern void fn_801D87CC();
extern void fn_801CE9D8();

u32 *fn_801CECFC(u32 const *arg) {
    u8 *base = lbl_8036C3D8;
    u32 *p;
    u32 *r;
    u32 *v;

    *(u32 *)(base + 0) = 0x3598;
    *(u32 *)(base + 0xc) = (u32)lbl_8021A3C0;
    fn_801AA4F8();
    fn_801DF584(base + 0x10, 0, 0x89);
    fn_801B0C68(base + 0x10, lbl_8021A538, 0x190);
    p = (u32 *)(base + 0x10);
    p[0x64] = arg[0];
    p[0x65] = arg[5];
    p[0x66] = 0;
    p[0x67] = 0;
    p[0x68] = 0;
    p[0x69] = 0;
    p[0x6A] = 0;
    p[0x6B] = 0;
    fn_801DB128((u8 *)p + 0x1B0);
    fn_801CDC98((u8 *)p + 0x1BC);
    p = (u32 *)(base + 0x10);
    p[0x7F] = 0;
    p[0x80] = 0;
    p[0x81] = 0;
    p[0x82] = 0;
    p[0x83] = 0;
    p[0x84] = 0;
    p[0x85] = 0;
    p[0x86] = 0;
    p[0x87] = 0;
    p[0x88] = 0;
    /* add `extern f32 fn_801DB734(s32);` at file scope if retail shows a bare `bl` with no conversion */
    r = fn_801DB734((u8 *)p + 0x1C0, arg[0]);
    v = 0;
    if (r != 0) {
        v = r;
    }
    if (v != 0) {
        return v;
    }
    fn_801D87CC();
    fn_801CE9D8();
    return 0;
}
