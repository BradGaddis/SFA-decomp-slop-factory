#include "types.h"

extern f32 lbl_8038ACD8;

extern void fn_801849A4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_80184810(s32 a, void *b);
extern void fn_80185370(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i, s32 j);
extern void fn_801855BC(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i, s32 j, s32 k, s32 l);
extern void fn_80182604(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_801862C0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_80188110(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i);
extern void fn_8018916C(s32 a);
extern void fn_801861BC(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_8018507C(s32 a, s32 b, s32 c);
extern void fn_80184F1C(s32 a, s32 b, s32 c, s32 d);

void fn_8016EBDC(f32 *p) {
    u8 b[4];
    u32 v;
    f32 s;

    fn_801849A4(4, 0, 0, 0, 0, 2, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 0);

    s = lbl_8038ACD8;
    b[0] = (u8)(s * p[0]);
    b[1] = (u8)(s * p[1]);
    b[2] = (u8)(s * p[2]);
    b[3] = (u8)(s * p[3]);
    v = *(u32 *)b;
    fn_80184810(4, &v);

    fn_80185370(0, 0xF, 0xF, 0xF, 0xA, 0, 0, 0, 1, 0);
    fn_801855BC(0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
    fn_80182604(0, 1, 1, 0, 1);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
    fn_8018916C(1);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_8018507C(1, 3, 0);
    fn_80184F1C(1, 4, 5, 7);
}
