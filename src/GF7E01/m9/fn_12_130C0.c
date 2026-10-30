#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern f32 fn_8015D214(void *);
extern void fn_80019BE0(f32);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80019898(s32, s32);
extern void fn_801621B0(u32, f32);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_86C[];
extern f32 lbl_12_rodata_870[];

void fn_12_130C0(u8 *arg0) {
    f32 t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_86C[0]);

    if (t <= lbl_12_rodata_870[0]) {
        *(u8 *) (arg0 + 0xF8) = 0;
    } else {
        *(u8 *) (arg0 + 0xF8) = 1;
        fn_80019BE0(fn_8015D214(arg0 + 0x40));
        fn_80019A1C(0);
        fn_80019A1C(1);
        fn_80019C50(arg0 + 0x110);
        fn_80019808(0, arg0 + 0x138, arg0 + 0x120);
        fn_80019898(0, 1);
        fn_801621B0(*(u32 *) (arg0 + 0xA8), t);
        fn_800198B8();
        fn_800198B8();
        fn_80019B90();
    }
}
