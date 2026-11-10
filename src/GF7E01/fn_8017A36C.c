#include "types.h"

extern const f32 lbl_8038AE28;
extern const f32 lbl_8038AE2C;
extern const f32 lbl_8038AE50;
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D1C4(void);
extern void fn_8015D25C(void *);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_8015D660(s32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_8015D840(f32, f32, f32);

void fn_8017A36C(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    f32 *q;
    u8 *tab;
    u8 *p;
    u8 raw[2];
    s16 k;

    fn_8015CD34();
    fn_8015D1C4();
    if (arg3 == 1) {
        fn_8015D8DC(lbl_8038AE50, lbl_8038AE28, lbl_8038AE28);
    }
    p = *(u8 **) (arg2 + 0xC);
    goto test;
body:
    if (k == -1) {
        goto minus1;
    }
    p += 2;
    tab = *(u8 **) (arg2 + 8);
    q = (f32 *) (arg1 + k * 0x20);
    switch (*(u8 *) (tab + k * 0x10 + 4)) {
    case 0:
        fn_8015D8DC(q[3], lbl_8038AE28, lbl_8038AE28);
        break;
    case 1:
        fn_8015D8DC(lbl_8038AE28, q[4], lbl_8038AE28);
        break;
    case 2:
        fn_8015D8DC(lbl_8038AE28, lbl_8038AE28, q[5]);
        break;
    case 3:
        fn_8015D8DC(q[3], q[4], q[5]);
        break;
    case 4:
        fn_8015D2A4(*(s16 *) ((u8 *) q + 0x18));
        break;
    case 5:
        fn_8015D484(*(s16 *) ((u8 *) q + 0x1A));
        break;
    case 6:
        fn_8015D660(*(s16 *) ((u8 *) q + 0x1C));
        break;
    case 7:
        fn_8015D840(q[0], q[1], q[2]);
        fn_8015D660(*(s16 *) ((u8 *) q + 0x1C));
        fn_8015D484(*(s16 *) ((u8 *) q + 0x1A));
        fn_8015D2A4(*(s16 *) ((u8 *) q + 0x18));
        break;
    case 8:
        fn_8015D840(q[0], lbl_8038AE2C, lbl_8038AE2C);
        break;
    case 9:
        fn_8015D840(lbl_8038AE2C, q[1], lbl_8038AE2C);
        break;
    case 10:
        fn_8015D840(lbl_8038AE2C, lbl_8038AE2C, q[2]);
        break;
    case 11:
        fn_8015D840(q[0], q[1], q[2]);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    fn_8015D25C(arg0 + k * 0x40);
    goto test;
minus1:
    fn_8015D1C4();
    if (arg3 == 1) {
        fn_8015D8DC(lbl_8038AE50, lbl_8038AE28, lbl_8038AE28);
    }
test:
    raw[1] = *(p + 0);
    raw[0] = *(p + 1);
    k = *(s16 *) raw;
    if (k != -2) {
        goto body;
    }
done:
    fn_8015CD98();
}
