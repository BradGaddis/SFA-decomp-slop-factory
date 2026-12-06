#include "types.h"

typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4;
typedef struct {
    u32 f0;
    s32 f4;
    u32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Entry18;

extern Entry18 lbl_802498B4[];
extern u32 fn_80176098(f32, f32, f32, f32);
extern f32 fn_8017703C(f32, f32, f32, f32, f32, f32);
extern u32 fn_80177F38(f32, f32, f32);
extern f32 *fn_801800C4(const f32 *, const f32 *, const f32 *);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_80176FD8(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
extern void fn_801966C4(s32);
extern void fn_801761A8(f32);
extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_80176218(s32);
extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_80177EC8(u32, f32, f32, f32);
extern void fn_80177EF0(u32, f32, f32, f32);
extern void fn_80177DE8(u32, u32);
extern u32 fn_80177E2C(u32, u32);
extern void fn_80177E7C(u32, f32, f32, f32);
extern void fn_80177F18(u32, u32);
extern s32 fn_800A16AC(void);
extern void fn_800A16B4(s32);
extern u32 fn_800A1460(u32, s16, s16, u32, u32, u32, u32, u32, f32, u32, f32, f32, f32, f32, f32, f32, f32);
extern f32 fn_800C3D54(void *);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_80162108(u32);
extern void fn_80160D18(s32, f32, f32);
extern void fn_8016213C(u32, u32, f32);
extern void fn_801966B8(s32, s32);
extern void fn_80196720(void);
extern void fn_8015CD98(void);

extern f32 lbl_803868F8;
extern f32 lbl_803868FC;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern const f32 lbl_80388FE0;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f64 lbl_80389058;
extern const f32 lbl_80389060;
extern const f32 lbl_8038908C;
extern const f32 lbl_80389090;
extern const f32 lbl_80389094;
extern const f32 lbl_80389098;
extern const f32 lbl_8038909C;
extern const f32 lbl_803890A0;
extern const f32 lbl_803890A4;
extern const f32 lbl_803890A8;
extern const f32 lbl_803890AC;
extern const f32 lbl_803890B0;
extern const f32 lbl_803890B4;

#define E (*(Entry18 *) ((u8 *) lbl_802498B4 + arg1))
#define FIELD0 (E.f0)
#define FIELDF4 (E.f4)
#define FIELD8 (E.f8)
#define FIELDFC (E.fC)
#define FIELDF10 (E.f10)
#define FIELD14 (E.f14)

void fn_800B3B38(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                 f32 farg0, f32 farg1) {
    f32 l0, l1, l2, l3, l4, l5;
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    s32 temp_r26;
    s32 *ep;
    f32 temp_f25;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f26;

    temp_f28 = lbl_80386904;
    temp_f29 = lbl_80386900;
    temp_f30 = lbl_803868FC;
    temp_f31 = lbl_803868F8;
    fn_80176FD8(&l0, &l1, &l2, &l3, &l4, &l5);
    fn_801966C4(arg3);
    fn_80176098(lbl_80388FE8, lbl_80388FE8, lbl_80388FE8, lbl_80388FE8);
    fn_801761A8(lbl_80388FE4);
    if (arg6 != 0) {
        fn_801775E4();
        fn_80176218(3);
        fn_80177604();
    }
    if (arg1 >= 0) {
        fn_8015CD34();
        fn_8015D1C4();
        fn_80177EC8(0, lbl_80388FE4, lbl_80388FE4, lbl_80388FE4);
        fn_80177EF0(0, lbl_80388FE4, lbl_80388FE4, lbl_80388FE4);
        fn_80177DE8(0, 1);
        fn_80177E2C(0, 1);
        fn_80177E7C(0, lbl_80389060, lbl_8038908C, lbl_80389090);
        fn_80177F18(0, 0x40);
        fn_80177F38(lbl_80388FE0, lbl_80388FE0, lbl_80388FE0);
        fn_8017703C(lbl_80388FE8, lbl_80388FE8, (f32) arg4, (f32) arg5, lbl_80388FE8, lbl_80388FE4);
        temp_f25 = (f32) arg4 / (f32) arg5;
        fn_80180218(0xCCC, temp_f25, lbl_80389094, lbl_80389098);
        fn_8017703C(lbl_80388FE8, lbl_80388FE8, (f32) arg4, (f32) arg5, lbl_80388FE8, lbl_80388FE4);
        fn_80180218(0xCCC, temp_f25, lbl_80389094, lbl_80389098);
        v0.v[0] = lbl_8038909C * farg1;
        v0.v[1] = lbl_803890A0 * farg1;
        v0.v[2] = lbl_803890A4 * farg1;
        v1.v[0] = lbl_80388FE8;
        v1.v[1] = lbl_80388FE8;
        v1.v[2] = lbl_80388FE8;
        v2.v[0] = lbl_80388FE8;
        v2.v[1] = lbl_80388FE4;
        v2.v[2] = lbl_80388FE8;
        fn_801800C4(v0.v, v1.v, v2.v);
        temp_r26 = fn_800A16AC();
        fn_800A16B4(0);
        fn_801775E4();
        fn_800A1460(0x10003A28, 0, 0, 0x20, 0x3C, 0x88, 0, 0, lbl_80388FE0, 0x10000714,
                    farg0, (f32) arg4 * lbl_803890A8, (f32) arg5 * lbl_803890A8,
                    lbl_80388FE8, lbl_80388FE8, lbl_803890AC, lbl_803890AC);
        fn_80177604();
        fn_800A16B4(temp_r26);
        fn_801775E4();
        arg1 *= 0x18;
        fn_8015D8DC(FIELD14, FIELD14, FIELD14);
        fn_80162108(FIELD0);
        ep = (s32 *) ((u8 *) lbl_802498B4 + arg1);
        if (*++ep >= 0) {
            if (arg0 != 0) {
                temp_f26 = lbl_80388FE0 * fn_800C3D54((void *) arg0);
            } else {
                temp_f26 = lbl_80388FE8;
            }
            if (arg2 == 0) {
                fn_80160D18(0, lbl_80388FE8, lbl_80388FE8);
            } else {
                fn_80160D18(0, FIELDFC, FIELDF10);
            }
            fn_8016213C(*ep, FIELD8, temp_f26);
        }
        fn_80177604();
        fn_8015CD98();
    }
    fn_801966B8(0, 0);
    fn_80196720();
    fn_8017703C(l0, l1, l2, l3, l4, l5);
    temp_f4 = lbl_803890B0 * temp_f30;
    fn_80180218((s32) (temp_f4 / lbl_803890B4), temp_f31, temp_f28, temp_f29);
}
