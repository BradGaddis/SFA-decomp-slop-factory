#include "types.h"

extern f32 lbl_80388CA4;
extern void fn_8015D214(void *);
extern void fn_80162108(u32);
extern void fn_800A523C(void *, f32);

void fn_800A51E0(u8 *arg0) {
    u8 *p = arg0 + 0x40;

    if (M2C_FIELD(arg0, s32 *, 0xA8) > 0) {
        fn_8015D214(p);
        fn_80162108(M2C_FIELD(p, u32 *, 0x68));
    }
    fn_800A523C(arg0, lbl_80388CA4);
}
