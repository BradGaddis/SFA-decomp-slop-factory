#include "types.h"

extern "C" {

extern "C" void fn_8015D214(void *);
extern "C" void fn_80019BE0(void);
extern "C" void fn_80019A1C(s32);
extern "C" void fn_80019C50(void *);
extern "C" void fn_80019808(s32, f32 *, f32 *);
extern "C" f32 fn_80070990(u32, void *, f32);
extern "C" void fn_800A22B4(u32);
extern "C" void fn_800198B8(void);
extern "C" void fn_80019B90(void);
extern const f32 lbl_80389B80;
extern const f32 lbl_80389B84;

void fn_800F66DC(u8 *p) {
    fn_8015D214(p + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019C50(p + 0x1F0);
    fn_80019808(0, (f32 *)(p + 0x218), (f32 *)(p + 0x200));
    if (fn_80070990(*(u32 *)(p + 0x1D8), p + 0x40, lbl_80389B80) > lbl_80389B84) {
        fn_800A22B4(*(u32 *)(p + 0x1D8));
    }
    fn_800198B8();
    fn_80019B90();
}
}
