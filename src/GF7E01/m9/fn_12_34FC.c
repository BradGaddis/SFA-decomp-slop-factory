#include "types.h"

extern const f32 lbl_12_rodata_240;
extern const f32 lbl_12_rodata_234;
extern const f32 lbl_12_rodata_2AC;
extern const f32 lbl_12_rodata_2B0;
extern const f32 lbl_12_rodata_2B4;
extern const f32 lbl_12_rodata_2B8;
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015D214(void *);
extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80019898(s32, s32);
extern void fn_8012427C(void *, void *);
extern void fn_801621B0(s32, f32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D660(s32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

void fn_12_34FC(u8 *self) {
    u8 *owner;
    u8 *other;
    f32 t;

    owner = *(u8 **) (self + 0x15C);
    t = fn_80070990(*(u32 *) (self + 0xA8), self + 0x40, lbl_12_rodata_240);
    if (*(f32 *) (owner + 0x184) < t) {
        t = *(f32 *) (owner + 0x184);
    }
    if (lbl_12_rodata_234 == t) {
        return;
    }
    if (!(*(u16 *) (self + 0x100) & 0x1000)) {
        return;
    }
    fn_8015D214(self + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (lbl_12_rodata_234 == *(f32 *) (self + 0xE8)) {
        other = *(u8 **) (self + 0x15C);
        if (lbl_12_rodata_234 == *(f32 *) (other + 0xE8)) {
            fn_80019C50(owner + 0x190);
            fn_80019808(0, owner + 0x1B8, owner + 0x1A0);
            fn_80019898(0, 1);
        } else {
            fn_8012427C(other + 0xE8, self + 0x70);
        }
    } else {
        fn_8012427C(self + 0xE8, self + 0x70);
    }
    fn_801621B0(*(u32 *) (self + 0xA8), t);
    fn_8015D840(lbl_12_rodata_2AC, lbl_12_rodata_2B0, lbl_12_rodata_2B4);
    fn_8015D660(*(s32 *) (self + 0x154));
    fn_801621B0(0x16B7, t);
    fn_8015D660(-*(s32 *) (self + 0x154));
    fn_8015D840(lbl_12_rodata_234, lbl_12_rodata_2B8, lbl_12_rodata_234);
    fn_8015D660(-*(s32 *) (self + 0x154));
    fn_801621B0(0x16B6, t);
    fn_80124254();
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
