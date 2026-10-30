#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern void fn_80019BE0(f32);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_8012427C(void *, void *);
extern void fn_8015D214(void *);
extern void fn_801621B0(u32, f32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_93C[];
extern f32 lbl_12_rodata_944[];

void fn_12_14D24(u8 *arg0) {
    f32 r = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_944[0]);
    f32 t = r;
    f32 m = *(f32 *) (arg0 + 0x19C);

    if (m < t) {
        t = m;
    }
    if (lbl_12_rodata_93C[0] != t) {
        fn_80019BE0(r);
        fn_80019A1C(0);
        if (lbl_12_rodata_93C[0] == *(f32 *) (arg0 + 0xE8)) {
            fn_80019C50(arg0 + 0x250);
            fn_80019808(0, arg0 + 0x278, arg0 + 0x260);
        } else {
            fn_8012427C(arg0 + 0xE8, arg0 + 0x70);
        }
        fn_8015D214(arg0 + 0x40);
        fn_801621B0(*(u32 *) (arg0 + 0xA8), t);
        fn_80124254();
        fn_800198B8();
        fn_80019B90();
    }
}
