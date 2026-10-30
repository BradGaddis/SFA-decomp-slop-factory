#include "types.h"

extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_8012427C(void *, void *);
extern void fn_800930D8(u32, u32, void *);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_93C[];

void fn_12_154A4(u8 *arg0) {
    fn_80019BE0();
    fn_80019A1C(0);
    if (lbl_12_rodata_93C[0] == *(f32 *) (arg0 + 0xE8)) {
        fn_80019C50(arg0 + 0x250);
        fn_80019808(0, arg0 + 0x278, arg0 + 0x260);
    } else {
        fn_8012427C(arg0 + 0xE8, arg0 + 0x70);
    }
    fn_800930D8(*(u32 *) (arg0 + 0xA8), *(u32 *) (arg0 + 0x150), arg0 + 0x40);
    fn_80124254();
    fn_800198B8();
    fn_80019B90();
}
