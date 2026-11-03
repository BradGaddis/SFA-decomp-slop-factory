#include "types.h"

extern u8 lbl_802FA640[];
extern u32 lbl_80385900;
extern f32 lbl_8038AD20;
extern f32 lbl_8038AD24;
extern f32 lbl_8038AD28;
extern char lbl_802954D8[];
extern char lbl_80295508[];
extern u32 lbl_8038697C;

extern void fn_80181810(void *p, u32 n);
extern void fn_80184CB0(s32 a, void *b, f32 c, f32 d, f32 e, f32 f);
extern void fn_80188110(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i);
extern void fn_80181D70(s32 a, const char *b);
extern void fn_80182604(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_80182218(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_801862C0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_80185370(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i, s32 j);
extern void fn_801849A4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_801819CC(const char *a);
extern u32 fn_80181854(void);
extern void DCFlushRange(void *p, u32 n);

void fn_8016F460(void) {
    u32 v;

    fn_80181810(lbl_802FA640, 0xC0);

    v = lbl_80385900;
    fn_80184CB0(0, &v, lbl_8038AD20, lbl_8038AD24, lbl_8038AD28, lbl_8038AD24);

    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);

    fn_80181D70(0, lbl_802954D8);
    fn_80182604(1, 1, 1, 0, 0);
    fn_80182218(0, 1, 4, 0, 0x7D);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    fn_80185370(0, 0xF, 8, 0xA, 0xF, 0, 0, 0, 1, 0);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801819CC(lbl_80295508);

    lbl_8038697C = fn_80181854();
    DCFlushRange(lbl_802FA640, lbl_8038697C);
}
