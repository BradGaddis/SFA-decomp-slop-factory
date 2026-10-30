#include "types.h"

extern void fn_800951BC(void *);
extern void fn_8003CB48(void *, s32);
extern void fn_80177604(void);
extern u8 lbl_802A2B60[];

void fn_13_450(u8 *p) {
    fn_800951BC(p);
    if ((*(u16 *)(lbl_802A2B60 + 0x148) & 1) != 0) {
        fn_8003CB48(*(void **)(p + 0x44), 1);
    } else {
        fn_8003CB48(*(void **)(p + 0x44), 0);
    }
    fn_80177604();
}
