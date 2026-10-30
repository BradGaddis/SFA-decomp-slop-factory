#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2E54;
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 *lbl_4_bss_270;

s32 fn_4_343C(void) {
    u8 *base;
    s32 i;

    if ((lbl_802A2E54 & 0x0E) != 0) {
        u8 *p = (u8 *)lbl_4_bss_270;
        if (p == NULL) {
            return 0;
        }
        base = p + *(u32 *)(p + 0x28);
        i = lbl_802A2B60[0x153] - 1;
        if (i < 0 || i >= *(s32 *)(p + 0x58)) {
            i = 0;
        }
        return *(s8 *)(base + i);
    }
    return 0;
}
