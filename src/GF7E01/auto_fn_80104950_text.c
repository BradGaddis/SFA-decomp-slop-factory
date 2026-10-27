#include "types.h"

void fn_8015D214(s32);
f32 fn_80070990(u32, void *, f32);
void fn_801621B0(u32, f32);
extern const f32 lbl_80389F28;
extern f32 lbl_80389F30;

void fn_80104950(u32 arg0) {
    f32 r;

    fn_8015D214(arg0 + 0x40);
    r = fn_80070990(M2C_FIELD(arg0, u32 *, 0x1C4), (void *) (arg0 + 0x40), lbl_80389F30);
    if (r != lbl_80389F28) {
        fn_801621B0(M2C_FIELD(arg0, u32 *, 0x1C4), r);
    }
}
