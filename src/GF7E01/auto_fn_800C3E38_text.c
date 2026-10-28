#include "types.h"
extern u32 fn_800C3E7C();
extern u32 fn_80146830();
extern u32 fn_80189FBC();

extern const f32 lbl_80389170;

u32 fn_800C3E38(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 != 0) {
        fn_80146830((s32) fn_800C3E7C, (s32) var_r3);
        var_r3 = fn_80189FBC(1U, 0x40U, lbl_80389170);
    }
    return var_r3;
}
