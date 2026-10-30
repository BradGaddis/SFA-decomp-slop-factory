#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern f32 fn_8015D214(void *);
extern void fn_80019BE0(f32);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80124374(void *);
extern void fn_801621B0(u32, f32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_AA0[];
extern f32 lbl_12_rodata_AA8[];

void fn_12_1A104(u8 *arg0) {
    f32 t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_AA8[0]);
    f32 m = *(f32 *) (arg0 + 0x160);

    if (m < t) {
        t = m;
    }
    if (lbl_12_rodata_AA0[0] == t) {
        *(u16 *) (arg0 + 6) &= ~2;
    } else {
        *(u16 *) (arg0 + 6) |= 2;
        fn_80019BE0(fn_8015D214(arg0 + 0x40));
        fn_80019A1C(0);
        if (lbl_12_rodata_AA0[0] == *(f32 *) (arg0 + 0x1F4)) {
            fn_80019C50(arg0 + 0x1E0);
            fn_80019808(0, arg0 + 0x1D4, arg0 + 0x1BC);
        } else {
            fn_80124374(arg0 + 0x1F4);
        }
        fn_801621B0(*(u32 *) (arg0 + 0xA8), t);
        fn_80124254();
        fn_800198B8();
        fn_80019B90();
    }
}
