#include "types.h"
extern u32 fn_8001A598();

u32 fn_8010506C(u32 arg0) {
    u8 sp8[0x40];
    s16 t;

    fn_8001A598(arg0, sp8);
    t = *(s16 *) (sp8 + 0x38);
    return (u32) ((3 - t) | (t - 3)) >> 0x1FU;
}
