#include "types.h"

extern u32 lbl_803839D8[];
extern s32 fn_801EDF88(void *, s32);

s32 fn_801EAE84(void) {
    u8 buf[0x40];
    lbl_803839D8[0] = 1;
    memset(buf, 0, 0x40);
    buf[4] = 0x80;
    *(u32 *)buf = 0x40;
    buf[8] = 0;
    fn_801EDF88(buf, 0x40);
    return 0;
}
