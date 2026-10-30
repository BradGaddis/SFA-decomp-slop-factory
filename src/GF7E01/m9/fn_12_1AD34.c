#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015D214(void *);
extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_801621B0(u32, f32);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_AC8[];
extern f32 lbl_12_rodata_ACC[];

void fn_12_1AD34(u8 *arg0) {
    f32 t;
    f32 m;

    if (*(s32 *) (arg0 + 0x34) != 0) {
        return;
    }
    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_AC8[0]);
    m = *(f32 *) (arg0 + 0x19C);
    if (m < t) {
        t = m;
    }
    if (lbl_12_rodata_ACC[0] == t) {
        *(u16 *) (arg0 + 6) &= ~2;
    } else {
        *(u16 *) (arg0 + 6) |= 2;
        if (!(*(u16 *) (arg0 + 0x100) & 0x1000)) {
            return;
        }
        fn_80019BE0();
        fn_80019A1C(0);
        if (lbl_12_rodata_ACC[0] == *(f32 *) (arg0 + 0xE8)) {
            fn_80019C50(arg0 + 0x220);
            fn_80019808(0, arg0 + 0x248, arg0 + 0x230);
        }
        fn_8015D214(arg0 + 0x40);
        fn_801621B0(*(u32 *) (arg0 + 0xA8), t);
        fn_800198B8();
        fn_80019B90();
    }
}
