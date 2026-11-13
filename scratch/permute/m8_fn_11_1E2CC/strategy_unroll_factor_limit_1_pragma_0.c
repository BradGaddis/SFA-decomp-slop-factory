#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_11_3E04C();
extern void fn_11_3E3D4();
extern void fn_11_3E41C();
extern void fn_11_3E51C();
extern void fn_11_3E554();
extern void fn_11_41FDC();
extern void fn_8015D1C4();
extern void fn_8015D2A4();
extern void fn_8015D25C();
extern void fn_8015D484();
extern void fn_8015D660();
extern void fn_8015D840();
extern void fn_8015D974();
extern void fn_8015EAE8();
extern void fn_80162108();
extern void fn_8001FCF0();
extern void fn_8001FD28();

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

extern Vec3 lbl_11_rodata_FC4;
extern f32 lbl_11_rodata_FD4;
extern f32 lbl_11_rodata_FD8;
extern f32 lbl_11_rodata_1018;

void fn_11_1E2CC(u8 *arg0) {
    u8 sp70[0x40] __attribute__((aligned(16)));
    u8 sp30[0x40];
    Vec4 sp20;
    Vec4 sp10;
    u8 *ptr;
    u32 v;
    u32 w;

    if (*(u32 *) (arg0 + 0x1B4) != 0) {
        ptr = (u8 *) *(u32 *) (arg0 + 0x1B4) + 0x38;
    } else {
        ptr = arg0 + 0x230;
    }

    v = *(u32 *) (arg0 + 0x104);
    if ((v == 6) || (v == 5)) {
        if (*(f32 *) (arg0 + 0x124) != lbl_11_rodata_FD8) {
            fn_11_3E3D4();
        }
        w = *(u32 *) (arg0 + 0x1B8);
        if (w != 0) {
            fn_11_3E41C(w);
        }
        fn_8015D1C4();
        fn_8015D840(*(f32 *) (arg0 + 0x80), *(f32 *) (arg0 + 0x84), *(f32 *) (arg0 + 0x88));
        fn_8015D840(lbl_11_rodata_FD4, lbl_11_rodata_1018, lbl_11_rodata_FD4);
        fn_8015D484(*(u32 *) (arg0 + 0x94));
        fn_8015D2A4(*(u32 *) (arg0 + 0x90));
        fn_8015D660(*(u32 *) (arg0 + 0x98));
        fn_8015D25C(sp70);
        fn_11_3E04C(arg0, *(s16 *) (arg0 + 0xF4), ptr, 0, 0, sp70);
        return;
    }

    *(Vec3 *) &sp20 = lbl_11_rodata_FC4;
    fn_8015D1C4();
    fn_8015D484(*(u32 *) (arg0 + 0x17C));
    fn_8015EAE8(&sp20, &sp20);
    *(Vec3 *) &sp10 = *(Vec3 *) &sp20;
    fn_11_41FDC(sp30, &sp10, *(u32 *) (arg0 + 0x180));
    fn_8015D1C4();
    fn_8015D840(*(f32 *) (arg0 + 0x80), *(f32 *) (arg0 + 0x84), *(f32 *) (arg0 + 0x88));
    fn_8015D974(sp30);
    fn_11_3E554(arg0);
    fn_8001FD28(arg0);
    fn_80162108(0x661);
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
}
