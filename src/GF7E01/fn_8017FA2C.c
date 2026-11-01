#include "types.h"

extern u8 lbl_802FC900[];
extern f32 lbl_8038AE70;
extern f32 lbl_8038AE74;
extern f32 lbl_8038AE78;
extern u32 lbl_803859E8;
extern char lbl_80295C60[];
extern char lbl_80295C90[];
extern u32 lbl_80386AD0;

extern void fn_80181810(void *p, u32 n);
extern void fn_80184CB0(s32 a, void *b, f32 c, f32 d, f32 e, f32 f);
extern void fn_80188110(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
                        s32 i);
extern void fn_80181D70(s32 a, const char *b);
extern void fn_801824C4(s32 a, s32 b, s32 c);
extern void fn_801862C0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_801850C4(s32 a, s32 b);
extern void fn_801849A4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_80184FD0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fn_801861BC(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_801819CC(const char *a);
extern u32 fn_80181854(void);
extern void DCFlushRange(void *p, u32 n);

void fn_8017FA2C(void) {
    u32 e;

    fn_80181810(lbl_802FC900, 0xA0);

    e = lbl_803859E8;
    fn_80184CB0(0, &e, lbl_8038AE70, lbl_8038AE74, lbl_8038AE78, lbl_8038AE74);

    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);

    fn_80181D70(0, lbl_80295C60);
    fn_801824C4(0, 1, 1);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 5);
    fn_801850C4(0, 4);
    fn_801849A4(4, 0, 0, 1, 0, 0, 2);
    fn_80184FD0(1, 4, 5, 0xF, 1, 1, 1);
    fn_801861BC(7, 0, 0, 7, 0);
    fn_801819CC(lbl_80295C90);

    lbl_80386AD0 = fn_80181854();
    DCFlushRange(lbl_802FC900, lbl_80386AD0);
}
