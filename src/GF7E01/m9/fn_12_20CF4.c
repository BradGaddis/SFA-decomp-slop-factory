#include "types.h"

extern f32 lbl_12_rodata_DA4[];
extern s16 fn_80091020(s16, f32);

void fn_12_20CF4(void *arg0) {
    f32 f = lbl_12_rodata_DA4[0];
    fn_80091020(*(s16 *) ((u8 *) arg0 + 0x13C), f);
}
