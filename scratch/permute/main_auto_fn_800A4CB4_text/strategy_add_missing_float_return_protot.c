#include "types.h"

extern const f32 lbl_80388C38;
extern const f32 lbl_80388DC0;
extern const f32 lbl_80388DC4;
extern void fn_8003D75C(void);
extern void fn_8015D214(void *);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D484(s32);
extern void fn_8015D25C(void *);
extern void fn_8015E974(void *, void *);
extern f32 fn_80061EE4(void *, void *, void *, s32, s32, f32);

void fn_800A4CB4(u8 *arg0) {
    f32 b[3];
    f32 a[3];
    __declspec(align(16)) f32 v2[4];
    __declspec(align(16)) f32 v1[4];
    f32 z;
    f32 d;
    f32 r;

    fn_8003D75C();
    fn_8015D214(arg0 + 0x40);
    fn_8015D840(lbl_80388DC0, lbl_80388C38, lbl_80388C38);
    fn_8015D484(0x4000);
    fn_8015D25C(arg0 + 0xF0);
    fn_8015D214(arg0 + 0x40);
    fn_8015D840(lbl_80388DC0, lbl_80388C38, lbl_80388C38);
    fn_8015D25C(arg0 + 0x130);
    M2C_FIELD(arg0, u32 *, 0xC4) = 0;
  d = M2C_FIELD(arg0, f32 *, 0xD0);
     z = lbl_80388C38;
    M2C_FIELD(arg0, f32 *, 0x170) = z;
    M2C_FIELD(arg0, f32 *, 0x174) = d;
    a[0] = d;
    a[1] = z;
    a[2] = z;
    b[0] = z;
    b[1] = z;
    b[2] = z;
    if (M2C_FIELD(arg0, u32 *, 0xC0) != 0) {
        fn_8015E974(v2, b);
        fn_8015E974(v1, a);
        /* add `extern f32 fn_80061EE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        r = fn_80061EE4(v2, v1, arg0 + 0x1A0, 0, 0x100, lbl_80388DC4);
        if (r >= lbl_80388C38) {
            M2C_FIELD(arg0, f32 *, 0x174) = M2C_FIELD(arg0, f32 *, 0x174) - r;
            M2C_FIELD(arg0, u32 *, 0xC4) = 1;
        }
    }
}
