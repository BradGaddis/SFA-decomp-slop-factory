#include "types.h"

extern f32 fn_80070990(void *, void *, f32);
extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_801621B0(void *, f32);
extern void fn_8001FCF0(void *);
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_CC;

void fn_17_4030(u8 *p) {
    f32 v = fn_80070990(*(void **)(p + 0xA8), p + 0x40, lbl_17_rodata_CC);
    if (v > lbl_17_rodata_C0) {
        fn_8001FD28(p);
        fn_8015D214(p + 0x40);
        fn_801621B0(*(void **)(p + 0xA8), v);
        fn_8001FCF0(p);
    }
}
