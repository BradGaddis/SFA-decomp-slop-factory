#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" __declspec(section ".sdata2") const f32 lbl_8038A5D4;
extern "C" __declspec(section ".sdata2") const f32 lbl_8038A5D8;
extern "C" __declspec(section ".sdata2") const f32 lbl_8038A5E8;
extern "C" __declspec(section ".sdata2") const f32 lbl_8038A5F8;
extern "C" __declspec(section ".sdata2") const f32 lbl_8038A654;
extern "C" __declspec(section ".sdata2") const f32 lbl_8038A658;
extern "C" __declspec(section ".sdata2") const f32 lbl_8038A65C;

extern "C" f32 fn_80070B80(void);
extern "C" void fn_80070C78(void *p, f32 a, f32 b);
extern "C" void fn_8015CD34(void);
extern "C" void fn_8015CD98(void);
extern "C" void fn_8015D214(void *p);
extern "C" void fn_8015D484(u32 a);
extern "C" void fn_8015D840(f32 a, f32 b, f32 c);
extern "C" void fn_8015D8DC(f32 a, f32 b, f32 c);
extern "C" void fn_801621B0(u32 a, f32 b);

extern "C" void fn_801184EC(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10[4] __attribute__((aligned(16)));
    u8 *p;
    s32 i;
    u32 off;
    f32 f0;
    f32 f30;
    f32 f31;

    p = (u8 *)arg0;
    off = 0;
    if (*(s8 *)(p + 0xEC) != 1) {
        return;
    }
    sp10[0] = *(f32 *)(p + 0x1B0);
    sp10[1] = *(f32 *)(p + 0x1B4);
    sp10[2] = *(f32 *)(p + 0x1B8);
    fn_80070C78(sp10, lbl_8038A5F8, lbl_8038A5D4);
    f30 = fn_80070B80();
    f0 = *(f32 *)(p + 0x1CC);
    if (f0 < f30) {
        f30 = f0;
    }
    if (f30 > lbl_8038A5D8) {
        fn_8015D214(p + 0x180);
        fn_8015D840(lbl_8038A5D8, lbl_8038A654 + *(f32 *)(p + 0x1C8), lbl_8038A5D8);
        fn_801621B0(0x26C, f30);
        f31 = lbl_8038A5E8;
        for (i = 0; i < 4; i++) {
            fn_8015CD34();
            fn_8015D840(-*(f32 *)(p + 0x1C4), lbl_8038A5D8, lbl_8038A5D8);
            fn_801621B0(0x268, f30);
            fn_8015D840(lbl_8038A658, lbl_8038A5E8 - *(f32 *)(p + 0x1C8), lbl_8038A5D8);
            fn_801621B0(0x264, f30);
            fn_8015CD98();
            off += 0x4000;
            fn_8015D484(off);
        }
    }
    if (*(u8 *)(p + 0xE1) != 1) {
        return;
    }
    fn_80070C78(p + 0x80, lbl_8038A5F8, lbl_8038A5D4);
    /* add `extern f32 fn_80070B80(s32);` at file scope if retail shows a bare `bl` with no conversion */
    f31 = fn_80070B80();
    if (lbl_8038A5D8 == f31) {
        return;
    }
    fn_8015D214(p + 0x40);
    fn_8015D840(lbl_8038A5D8, *(f32 *)(p + 0x1C8), lbl_8038A5D8);
    fn_8015D8DC(lbl_8038A65C, lbl_8038A65C, lbl_8038A65C);
    fn_801621B0(0x5CD, f31);
}
