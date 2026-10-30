#include "types.h"

extern const f32 lbl_12_rodata_7E4[];
extern const f32 lbl_12_rodata_7D8[];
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

void fn_12_121B4(u8 *arg0) {
    f32 t;
    u8 *p;

    if (!(*(u16 *) (arg0 + 0x100) & 0x1000)) {
        return;
    }
    t = fn_80070990(*(u32 *) (arg0 + 0xA8), arg0 + 0x40, lbl_12_rodata_7E4[0]);
    if (lbl_12_rodata_7D8[0] == t) {
        *(u16 *) (arg0 + 0x100) &= ~0x100;
        return;
    }
    *(u16 *) (arg0 + 0x100) |= 0x100;
    fn_8015D214(arg0 + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (lbl_12_rodata_7D8[0] == *(f32 *) (arg0 + 0xE8)) {
        p = *(u8 **) (arg0 + 0x10);
        fn_80019C50(p + 0x190);
        fn_80019808(0, p + 0x1B8, p + 0x1A0);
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
