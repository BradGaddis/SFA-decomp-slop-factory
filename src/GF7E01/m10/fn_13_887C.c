#include "types.h"

extern void fn_8015D214(void *);
extern void fn_8001FD28(void *);
extern void fn_801621B0(void *, f32);
extern void fn_80162108(void *);
extern void fn_8001FCF0(void *);
extern const f32 lbl_13_rodata_700;

void fn_13_887C(u8 *p) {
    fn_8015D214(p + 0x40);
    fn_8001FD28(p);
    if (*(f32 *)(p + 0x1A8) < lbl_13_rodata_700) {
        fn_801621B0(*(void **)(p + 0xA8), *(f32 *)(p + 0x1A8) / lbl_13_rodata_700);
    } else {
        fn_80162108(*(void **)(p + 0xA8));
    }
    fn_8001FCF0(p);
}
