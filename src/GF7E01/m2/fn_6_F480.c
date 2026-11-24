#include "types.h"

extern const f32 lbl_6_rodata_790;
extern const f32 lbl_6_rodata_794;
extern const f32 lbl_6_rodata_798;
extern const f32 lbl_6_rodata_79C;
extern const f32 lbl_6_rodata_7A0;
extern const f32 lbl_6_rodata_7A4;
extern const f32 lbl_6_rodata_7A8;
extern const f32 lbl_6_rodata_818;
extern const f32 lbl_6_rodata_874;
extern const f32 lbl_6_rodata_87C;
extern const f32 lbl_6_rodata_880;
extern const f32 lbl_6_rodata_884;
extern const f32 lbl_6_rodata_8E4;
extern const f32 lbl_6_rodata_950;
extern const f32 lbl_6_rodata_954;
extern const f32 lbl_6_rodata_958;
extern const f32 lbl_6_rodata_95C;
extern const f32 lbl_6_rodata_960;
extern u32 lbl_6_data_B68[];
extern u32 lbl_6_data_B7C[];
extern u8 lbl_6_rodata_7BC[];
extern u8 lbl_6_rodata_7C0[];
extern u8 lbl_6_rodata_8F8[];
extern u8 lbl_6_rodata_900[];
extern u8 lbl_6_rodata_908[];
extern u8 lbl_6_rodata_940[];
extern u8 lbl_6_rodata_948[];
extern u8 lbl_6_rodata_964[];
extern u8 lbl_6_rodata_968[];

extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A6CF4(s32, const char *, ...);
extern void fn_800A6738(const char *, ...);
extern void fn_800A0FF0(s32, s32, s32, f32, f32, f32);
extern void fn_800A03A4(s32, u8 *, u8 *, f32, s32);
extern s32 fn_8001CC7C(void);
extern s32 fn_8001C924(s32);
extern void *fn_8001CAB4(s32);
extern s32 fn_8001C644(s32, s32);
extern s32 fn_8001C51C(s32, s32);
extern void fn_6_C1B8(s32, s32, s32, u8 *);
extern void fn_6_C108(s32, s32, u8 *);

void fn_6_F480(u8 *p) {
    u8 *q;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 i;
    s32 n;
    s32 v;

    q = (u8 *)(*(u32 *)(*(u32 *)(p + 0x1D4) + 0x10));
    *(u8 *)(q + (*(s32 *)(p + 0x98) * 0x10) + 8) = 1;

    if (*(s32 *)(p + 0x88) == 1) {
        fn_801775E4();
        fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794,
                    lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
        fn_80180218(0x2000, lbl_6_rodata_7A0, lbl_6_rodata_7A4,
                    lbl_6_rodata_7A8);
        fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C,
                    *(f32 *)(p + 0xB8));
        fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_940);
        fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C,
                    lbl_6_rodata_79C);
        fn_6_C108(0x1B, 0x17B, lbl_6_rodata_948);

        switch (*(u8 *)(p + 0x50)) {
        case 0x46:
        case 0x47:
            fn_6_C1B8(0xCD, 0x36, 0xF0, lbl_6_rodata_8F8);
            b = (fn_8001CC7C() == 0x14) ? 1 : 2;
            n = ((b + fn_8001CC7C()) > 8) ? 8 : (b + fn_8001CC7C());
            if ((b + fn_8001CC7C()) > 8) {
                a = (s32)lbl_6_rodata_950;
                fn_800A1160(0x10020084, a, (s32)lbl_6_rodata_954,
                            *(f32 *)(p + 0xB4));
                fn_800A1160(0x10020085, a, (s32)lbl_6_rodata_958,
                            *(f32 *)(p + 0xB4));
            }
            d = (s32)lbl_6_rodata_874;
            c = (s32)lbl_6_rodata_8E4;
            for (i = 0; i < n; i++) {
                if (*(u8 *)(p + 0x2FF) ==
                    i + (s32)(s8) * (u8 *)(p + 0x13E)) {
                    fn_800A0FF0(0x10020083, d,
                                (s32)(((f32)i * lbl_6_rodata_87C +
                                       lbl_6_rodata_95C) -
                                      lbl_6_rodata_960),
                                *(f32 *)(p + 0xB4), lbl_6_rodata_880,
                                lbl_6_rodata_79C);
                }
                fn_800A719C(d, (s32)((f32)i * lbl_6_rodata_87C +
                                     lbl_6_rodata_95C));
                if (fn_8001CC7C() == 0x14) {
                    if (i + (s32)(s8) * (u8 *)(p + 0x13E) ==
                        fn_8001CC7C()) {
                        v = fn_8001C924(-2);
                    } else {
                        v = fn_8001C924(i +
                                        (s32)(s8) * (u8 *)(p + 0x13E));
                    }
                    fn_800A6CF4(c, (const char *)lbl_6_rodata_7BC, v);
                } else {
                    if (i + (s32)(s8) * (u8 *)(p + 0x13E) ==
                        fn_8001CC7C()) {
                        v = fn_8001C924(-1);
                    } else if (i + (s32)(s8) * (u8 *)(p + 0x13E) ==
                               fn_8001CC7C() + 1) {
                        v = fn_8001C924(-2);
                    } else {
                        v = fn_8001C924(i +
                                        (s32)(s8) * (u8 *)(p + 0x13E));
                    }
                    fn_800A6CF4(c, (const char *)lbl_6_rodata_7BC, v);
                }
            }

            if (fn_8001CC7C() < 0x14) {
                if (*(u8 *)(p + 0x2FF) == fn_8001CC7C()) {
                    break;
                }
            }
            q = fn_8001CAB4((s32)(s8) * (u8 *)(p + 0x2FD));
            for (i = 0; i < 4; i++) {
                fn_800A719C(lbl_6_data_B68[i], lbl_6_data_B7C[i]);
                v = (i == 0) ? 0 : (4 - i);
                a = fn_8001C644((s32)(s8) * (u8 *)(p + 0x2FD), v);
                fn_800A6738((const char *)lbl_6_rodata_7C0, a);
            }
            fn_800A719C(lbl_6_data_B68[4], lbl_6_data_B7C[4]);
            a = fn_8001C51C((s32)(s8) * (u8 *)(p + 0x2FD), -1);
            fn_800A6738((const char *)lbl_6_rodata_7C0, a);

            if ((s8) * (u8 *)(q + 0x14) == 0) {
                fn_6_C1B8(0xCD, 0x62, 0x190, lbl_6_rodata_900);
            } else {
                fn_6_C1B8(0xCD, 0x5F, 0x190, lbl_6_rodata_908);
                fn_800A719C(0xCD, 0x80);
                if (*(u16 *)(q + 0x62) != 0) {
                    fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C,
                                lbl_6_rodata_79C, lbl_6_rodata_79C);
                } else {
                    fn_800A7134(lbl_6_rodata_884, lbl_6_rodata_79C,
                                lbl_6_rodata_79C, lbl_6_rodata_79C);
                }
                fn_800A6CF4(0x190, (const char *)lbl_6_rodata_7C0,
                            *(s32 *)(q + 0x30));
                fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C,
                            lbl_6_rodata_79C, lbl_6_rodata_79C);
            }
            break;
        }

        switch (*(u8 *)(p + 0x50)) {
        case 0x47:
            fn_800A03A4(*(s32 *)(p + 0x4C), lbl_6_rodata_964,
                        lbl_6_rodata_968, *(f32 *)(p + 0xB4),
                        2 - (s32)(s8) * (u8 *)(p + 0x15D));
            break;
        }
        fn_80177604();
    }
}
