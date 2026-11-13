#include "types.h"

extern void fn_8003D75C(u8 *);
extern s32 fn_8015D214(u8 *);
extern void fn_8015D840(s32, f32, f32, f32);
extern void fn_8015CD34(void);
extern void fn_8015D660(s32, s32);
extern void fn_8015D25C(u8 *);
extern void fn_8015CD98(void);
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6E8;

void fn_8011BF34(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 *base = self;
    u8 *p;
    s32 i;
    u32 v;
    s32 r;

    fn_8003D75C(self);
    r = fn_8015D214(self + 0x40);
    fn_8015D840(r, lbl_8038A6D8, lbl_8038A6E8, lbl_8038A6D8);
    p = base;
    i = 0;
    while (i < (s8) *(u8 *) (base + 0xE3)) {
        fn_8015CD34();
        switch (i) {
        case 0:
            v = *(u32 *) (base + 0xE8);
            fn_8015D660(0x8000 - v, v);
            break;
        case 1:
            v = *(u32 *) (base + 0xE8);
            fn_8015D660((0x91C7 - v) - *(s32 *) (base + 0xEC), v);
            break;
        case 2:
            v = *(u32 *) (base + 0xF0);
            fn_8015D660(*(u32 *) (base + 0xE8) + 0x871C - v, v);
            break;
        }
        fn_8015D25C(p + 0x100);
        fn_8015CD98();
        p += 0x40;
        i += 1;
    }

}
