#include "types.h"
extern s32 lbl_19_bss_39C;
extern s32 lbl_19_bss_398;
void fn_19_7C60(u16 v) {
    s32 dv = (s16) v - (s16) lbl_19_bss_39C;
    lbl_19_bss_39C = v;
    lbl_19_bss_398 = dv;
}
__declspec(section ".text") static const u8 pad[16] = {0};
