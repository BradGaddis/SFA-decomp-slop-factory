#include "types.h"

extern u8 lbl_802FA8E0[];
extern u32 lbl_8038AD4C;
extern u32 lbl_8038AD50;
extern f32 lbl_8038AD40;
extern f32 lbl_8038AD44;
extern f32 lbl_8038AD48;
extern u32 lbl_8038590C;
extern char lbl_802955F8[];
extern char lbl_80295628[];
extern u32 lbl_80386980;

extern void fn_80181810(void *p, u32 n);
extern void fn_80185830(s32 a, void *b);
extern void fn_80185EA8(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_80184CB0(s32 a, void *b, f32 c, f32 d, f32 e, f32 f);
extern void fn_80188110(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i);
extern void fn_80181D70(s32 a, const char *b);
extern void fn_80182604(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_80182218(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_801862C0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_80185370(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i, s32 j);
extern void fn_801855BC(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i, s32 j, s32 k, s32 l);
extern void fn_801849A4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_801819CC(const char *a);
extern void fn_80182458(s32 a);
extern u32 fn_80181854(void);
extern void DCFlushRange(void *p, u32 n);

void fn_80170B48(void) {
    volatile u32 a = lbl_8038AD4C;
    volatile u32 b = lbl_8038AD50;
    u32 c;
    u32 d;
    u32 e;

    fn_80181810(lbl_802FA8E0, 0x120);

    c = a;
    fn_80185830(1, &c);
    d = b;
    fn_80185830(2, &d);

    fn_80185EA8(1, 0, 3, 2, 3);

    e = lbl_8038590C;
    fn_80184CB0(0, &e, lbl_8038AD40, lbl_8038AD44, lbl_8038AD48, lbl_8038AD44);

    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);

    fn_80181D70(0, lbl_802955F8);
    fn_80182604(1, 1, 3, 0, 0);
    fn_80182218(0, 1, 4, 0, 0x7D);
    fn_801862C0(0, 0, 0, 0xFF, 0, 1, 0xFF);
    fn_801862C0(2, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
    fn_80185370(0, 0xF, 8, 2, 0xF, 0, 0, 0, 1, 3);
    fn_801855BC(0, 7, 7, 7, 7, 0, 0, 0, 1, 3, 0, 1);
    fn_80185370(1, 0xF, 8, 4, 6, 0, 0, 0, 1, 0);
    fn_801855BC(1, 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 0);
    fn_80185370(2, 0xF, 0, 0xA, 0xF, 0, 0, 0, 1, 0);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801819CC(lbl_80295628);

    fn_80182458(0);
    lbl_80386980 = fn_80181854();
    DCFlushRange(lbl_802FA8E0, lbl_80386980);
}
