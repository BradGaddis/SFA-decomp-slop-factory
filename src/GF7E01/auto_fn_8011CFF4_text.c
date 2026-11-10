#include "types.h"

extern f32 lbl_8038A6D8;
extern f32 lbl_8038A6DC;
extern f32 lbl_8038A768;
extern f32 lbl_8038A76C;

extern f32 fn_80070990(s32, void *, f32);
extern void fn_8015D214(void *);
extern void fn_801621B0(s32, f32);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);

void fn_8011CFF4(u8 *arg0) {
    u8 *p;
    s32 i;
    s32 id;
    f32 f;

    p = *(u8 **) (arg0 + 0xC0);
    for (i = 0; i < 9; i++) {
        switch (i) {
        case 0:
            id = 0x1D66;
            break;
        case 1:
            id = 0x1D68;
            break;
        case 2:
            id = 0x1DA0;
            break;
        case 3:
            id = 0x1DA2;
            break;
        default:
            goto next;
        }
        f = fn_80070990(*(s32 *) (p + 0xA8), p + 0x40, lbl_8038A6DC);
        fn_8015D214(p + 0x40);
        fn_801621B0(id, f);
    next:
        p += 0xC0;
    }
    if (*(s8 *) (arg0 + 0x154) == 0) {
        fn_8015D1C4();
        fn_8015D840(lbl_8038A6D8, lbl_8038A768, lbl_8038A76C);
        fn_801621B0(0x1D45, lbl_8038A6DC);
    }
}
