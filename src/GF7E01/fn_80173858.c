#include "types.h"

extern u8 lbl_802FAE00[];
extern u8 lbl_802957C0[];
extern u8 lbl_802957F0[];
extern u32 lbl_8038699C;

extern void fn_80181810(void *p, u32 n);
extern void fn_80188110(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g,
                        u32 h, u32 i);
extern void fn_80181D70(u32 a, void *p);
extern void fn_80182604(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void fn_80182218(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void fn_801862C0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern u32 fn_80181854(void);
extern void fn_80185370(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g,
                        u32 h, u32 i, u32 j);
extern void fn_801849A4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void DCFlushRange(void *p, u32 n);

void fn_80173858(void) {
    fn_80181810(lbl_802FAE00, 0xa0);
    fn_80188110(0, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c);
    fn_80181D70(0, lbl_802957C0);
    fn_80182604(1, 1, 1, 0, 0);
    fn_80182218(0, 1, 4, 0, 0x7d);
    fn_801862C0(0, 0, 0, 4, 0xff, 0xff, 0xff);
    fn_80185370(0, 0xf, 8, 0xa, 0xf, 0, 0, 0, 1, 0);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_801819CC(lbl_802957F0);
    lbl_8038699C = fn_80181854();
    DCFlushRange(lbl_802FAE00, lbl_8038699C);
}
