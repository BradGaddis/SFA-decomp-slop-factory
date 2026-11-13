#include "types.h"

extern const f32 lbl_13_rodata_6A0[];
extern void fn_80070C78(void *, f32, f32);
extern f32 fn_80070B80(void);
extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_801621B0(s32, f32);
extern void fn_8015CD34(void);
extern void fn_8015D660(s32);
extern void fn_8015D2A4(s32);
extern void fn_8015CD98(void);
extern void fn_8001FCF0(void *);

void fn_13_7070(u8 *self) {
    s32 i;
    u8 *q;
    s32 k;
    f32 v;
    u32 b0;

    fn_80070C78(self + 0x80, *(f32 *) (self + 0xec), *(f32 *) (self + 0xf0));
    v = fn_80070B80();
    if (v <= lbl_13_rodata_6A0[0]) {
        return;
    }
    fn_8001FD28(self);
    fn_8015D214(self + 0x40);
    fn_801621B0(0x1632, v);
    q = self;
    k = 0;
    for (i = 0; i < 3; i++) {
        fn_8015CD34();
        fn_8015D660(k);
        fn_8015D2A4(*(s32 *) (q + 0x16c));
        fn_801621B0(0x1634, v);
        fn_8015CD98();
        q += 4;
        k += 0x5555;
    }
    fn_8001FCF0(self);
}
