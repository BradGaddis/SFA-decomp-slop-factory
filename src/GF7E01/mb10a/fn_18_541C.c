#include "types.h"

extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_7C;
extern const f32 lbl_18_rodata_E0;
extern const f32 lbl_18_rodata_E8;
extern u8 *lbl_80385B10;

extern f32 fn_8015ECE4(const f32 *);
extern f32 fn_8003C180(u32, f32, f32, f32);
extern void fn_80162610(s32);
extern void fn_8016255C(u32, f32, f32);
extern void fn_801625C0(f32, f32, f32);
extern void fn_8015D214(void *);
extern void fn_801621B0(u32, f32);
extern void fn_8008ABB4(void);
extern void fn_8001FD28(u8 *);
extern void fn_8001FCF0(u8 *);

void fn_18_541C(u8 *p) {
    f32 f31;
    f32 f30;
    f32 v[3];
    f32 q;
    f32 t;
    f32 res;
    f32 c;
    f32 s;

    if (*(f32 *)(p + 0x114) > lbl_18_rodata_74) {
        v[0] = *(f32 *)(lbl_80385B10 + 0x100) - *(f32 *)(p + 0x70);
        v[1] = *(f32 *)(lbl_80385B10 + 0x104) - *(f32 *)(p + 0x74);
        v[2] = *(f32 *)(lbl_80385B10 + 0x108) - *(f32 *)(p + 0x78);
        t = fn_8015ECE4(v);
        q = *(f32 *)(p + 0x114);
        *(f32 *)(p + 0x114) = (q > lbl_18_rodata_7C) ? lbl_18_rodata_7C : q;
        res = fn_8003C180(0, (t - lbl_18_rodata_E8) - lbl_18_rodata_E0,
                          lbl_18_rodata_E8 + t,
                          lbl_18_rodata_7C - *(f32 *)(p + 0x114));
        s = lbl_18_rodata_E0 + res;
        f31 = lbl_18_rodata_74;
        f31 = (f31 > res) ? lbl_18_rodata_74 : res;
        f30 = *(f32 *)(lbl_80385B10 + 0x80);
        f30 = (f30 > s) ? f30 : s;
        fn_80162610(1);
        fn_8016255C(0, f31, f30);
        fn_801625C0(lbl_18_rodata_7C, lbl_18_rodata_7C, lbl_18_rodata_7C);
        fn_8015D214(p + 0x40);
        fn_801621B0(*(u32 *)(p + 0xA8), *(f32 *)(p + 0x110));
        fn_8008ABB4();
        fn_80162610(0);
    } else {
        fn_8001FD28(p);
        fn_8015D214(p + 0x40);
        fn_801621B0(*(u32 *)(p + 0xA8), *(f32 *)(p + 0x110));
        fn_8001FCF0(p);
    }
}
