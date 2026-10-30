#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2900;

extern void fn_800951BC(void);
extern void fn_8003CB48(u32, s32);
extern void fn_80177604(void);

void fn_4_9C0(u8 *self) {
    fn_800951BC();
    if (*(u16 *)(lbl_802A2B60 + 0x148) & 1) {
        fn_8003CB48(*(u32 *)(self + 0x40), 1);
    } else {
        fn_8003CB48(*(u32 *)(self + 0x40), 0);
    }
    fn_80177604();
}
