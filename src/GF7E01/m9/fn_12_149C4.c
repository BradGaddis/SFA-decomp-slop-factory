#include "types.h"

extern const f32 lbl_12_rodata_87C[];
extern const f32 lbl_12_rodata_870[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015D214(void *);
extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80019898(s32, s32);
extern void fn_8012427C(void *, void *);
extern void fn_801621B0(s32, f32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

void fn_12_149C4(u8 *arg0) {
    f32 t;

    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_87C[0]);
    if (*(f32 *) (arg0 + 0x150) < t) {
        t = *(f32 *) (arg0 + 0x150);
    }
    if (lbl_12_rodata_870[0] == t) {
        *(u16 *) (arg0 + 0x100) &= ~0x100;
        return;
    }
    *(u16 *) (arg0 + 0x100) |= 0x100;
    if (!(*(u16 *) (arg0 + 0x100) & 0x1000)) {
        return;
    }
    fn_8015D214(arg0 + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (lbl_12_rodata_870[0] == *(f32 *) (arg0 + 0xE8)) {
        fn_80019C50(arg0 + 0x190);
        fn_80019808(0, arg0 + 0x1B8, arg0 + 0x1A0);
        fn_80019898(0, 1);
    } else {
        fn_8012427C(arg0 + 0xE8, arg0 + 0x70);
    }
    fn_801621B0(*(u32 *) (arg0 + 0xA8), t);
    fn_80124254();
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
