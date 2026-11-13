#include "types.h"

extern const f32 lbl_6_rodata_790;
extern const f32 lbl_6_rodata_794;
extern const f32 lbl_6_rodata_798;
extern const f32 lbl_6_rodata_79C;
extern const f32 lbl_6_rodata_7A0;
extern const f32 lbl_6_rodata_7A4;
extern const f32 lbl_6_rodata_7A8;
extern const f32 lbl_6_rodata_7C4;
extern const f32 lbl_6_rodata_7C8;
extern const f32 lbl_6_rodata_7CC;
extern const f32 lbl_6_rodata_7F0;
extern const f32 lbl_6_rodata_7F4;
extern const f32 lbl_6_rodata_7F8;
extern const f32 lbl_6_rodata_7FC;
extern const f64 lbl_6_rodata_818;
extern u32 lbl_6_data_B68[];
extern u32 lbl_6_data_B7C[];
extern u8 lbl_802A2D0C[];
extern const char lbl_6_rodata_7AC[];
extern const char lbl_6_rodata_7B4[];
extern const char lbl_6_rodata_7BC[];
extern const char lbl_6_rodata_7C0[];
extern const char lbl_6_rodata_7D0[];
extern const char lbl_6_rodata_7E0[];
extern const char lbl_6_rodata_800[];
extern const char lbl_6_rodata_80C[];

extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A6CF4(s32, const char *, ...);
extern void fn_800A6738(const char *, ...);
extern void fn_6_C1B8(s32, s32, s32, const char *);
extern void fn_6_C108(s32, s32, const char *);
extern s32 fn_8001C924(s32);
extern void fn_8001CAB4(s32);
extern s32 fn_8001C644(s32, s32);
extern s32 fn_8001C51C(s32, s32);
extern void fn_801F7320(char *, const char *, ...);

void fn_6_D860(u8 *p) {
    u8 *q;
    s32 i;
    s32 n;
    s32 a;
    s32 b;
    char buf2[12];
    char buf[12];

    q = *(u8 **)(p + 0x1D4);
    q = *(u8 **)(q + 0x10);
    q += *(u32 *)(p + 0x98) * 16;
    q[8] = 1;

    if (*(u32 *)(p + 0x88) != 1) {
        return;
    }

    fn_801775E4();
    fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794,
                lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
    fn_80180218(0x2000, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8);
    fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C,
                *(f32 *)(p + 0xB8));
    fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_7AC);
    fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C,
                lbl_6_rodata_79C);

    if (*(u8 *)(p + 0x50) != 0x56) {
        fn_80177604();
        return;
    }

    fn_6_C1B8(0xCD, 0x36, 0xF0, lbl_6_rodata_7B4);
    fn_800A70F4(lbl_6_rodata_79C, lbl_6_rodata_79C);
    fn_800A719C(0x1B, 0x37);
    a = fn_8001C924((s32)(s8) * (u8 *)(p + 0x2FD));
    fn_800A6CF4(0x96, lbl_6_rodata_7BC, a);
    fn_800A70F4(lbl_6_rodata_79C, lbl_6_rodata_79C);
    fn_8001CAB4((s32)(s8) * (u8 *)(p + 0x2FD));

    for (i = 0; i < 4; i++) {
        fn_800A719C(lbl_6_data_B68[i], lbl_6_data_B7C[i]);
        n = (i != 0) ? (4 - i) : 0;
        /* add `extern f32 fn_8001C644(s32);` at file scope if retail shows a bare `bl` with no conversion */
        a = fn_8001C644((s32)(s8) * (u8 *)(p + 0x2FD), n);
        fn_800A6738(lbl_6_rodata_7C0, a);
    }
    fn_800A719C(lbl_6_data_B68[4], lbl_6_data_B7C[4]);
    /* add `extern f32 fn_8001C51C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    a = fn_8001C51C((s32)(s8) * (u8 *)(p + 0x2FD), -1);
    fn_800A6738(lbl_6_rodata_7C0, a);

    a = (s32) lbl_6_rodata_7C4;
    b = (s32) lbl_6_rodata_7C8;
    fn_800A1160(0x1002081, a, b, lbl_6_rodata_79C);
    fn_800A719C(a, (s32) lbl_6_rodata_7CC);

    fn_800A6CF4(0xB4, lbl_6_rodata_7BC,
                (*(u8 *)(lbl_802A2D0C + 6) == 1) ? lbl_6_rodata_7D0
                                                 : lbl_6_rodata_7E0);

    fn_800A1160(0x1002083, (s32) lbl_6_rodata_7F0,
                (s32)(lbl_6_rodata_7F4 +
                      (f32)(*(u8 *)(p + 0x303) * 0x24) - lbl_6_rodata_7F8),
                *(f32 *)(p + 0xB4));

    b = (s32) lbl_6_rodata_7FC;
    for (i = 0; i < 3; i++) {
        fn_801F7320(buf, lbl_6_rodata_800, i + 1);
        fn_6_C1B8(b, (s32)(lbl_6_rodata_7F4 + (f32)(i * 0x24)), 0xD8, buf);
    }
    fn_801F7320(buf2, lbl_6_rodata_80C, *(u8 *)(p + 0x303) + 1);
    fn_6_C108(0x1B, 0x17B, buf2);
    fn_80177604();
}
