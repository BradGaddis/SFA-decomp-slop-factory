#include "types.h"
extern u8 lbl_802344D0[];
extern u8 lbl_12_bss_2D0[];
void fn_12_20264(void *arg0) {
    s32 i = *(s16 *) ((u8 *) arg0 + 0xB4);
    ((u32 *) lbl_802344D0)[i] = 0;
    *(u32 *) lbl_12_bss_2D0 = 0;
}
