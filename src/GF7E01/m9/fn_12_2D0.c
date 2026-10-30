#include "types.h"

extern void fn_800951BC(void);
extern void fn_8003CB48(u32, u32);
extern void fn_80177604(void);
extern u8 lbl_802A2B60[];

void fn_12_2D0(void *arg0) {
    fn_800951BC();
    if (*(u16 *) (lbl_802A2B60 + 0x148) & 1) {
        fn_8003CB48(*(u32 *) ((u8 *) arg0 + 0x44), 1);
    } else {
        fn_8003CB48(*(u32 *) ((u8 *) arg0 + 0x44), 0);
    }
    fn_80177604();
}
