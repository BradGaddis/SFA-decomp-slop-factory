#include "types.h"

void *memset(void *, s32, u32);
void fn_801F7320(void *, void *, s32, ...);
void fn_8001A884(void *, void *, u32, void *);
void fn_80020DAC();
extern u8 lbl_8020A018[];
extern u8 lbl_802A50C0[];
extern u8 lbl_802A64C0[];

u32 fn_80020D1C(s32 arg0) {
    memset(lbl_802A50C0, 0, 0x1400);
    if ((arg0 < 0) || (arg0 >= 0x12)) {
        arg0 = 0;
    }
    fn_801F7320(lbl_802A64C0, lbl_8020A018, arg0 + 1);
    fn_8001A884(lbl_802A50C0, lbl_802A64C0, 0x1400, (void *) fn_80020DAC);
    return 0U;
}
