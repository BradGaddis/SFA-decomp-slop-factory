#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015D660(u32);
extern void fn_801621B0(s32, f32);
extern f32 lbl_12_rodata_7E4[];

void fn_12_11CC8(u8 *arg0) {
    f32 t;
    f32 m;

    if (*(u8 *) (arg0 + 0x1F1) == 0) {
        t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_7E4[0]);
        m = *(f32 *) (arg0 + 0x184);
        if (m < t) {
            t = m;
        }
        fn_8015D660(*(u32 *) (arg0 + 0x1F8));
        fn_801621B0(0x8B4, t);
    }
}
