#include "types.h"

typedef struct {
    u8 pad[8];
    u8 f8;
    u8 pad2[7];
} Elem16;

extern void fn_801775E4();
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_80177604();
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A8DF0(f32, f32);
extern void fn_800A8E04(f32, f32, f32, f32);
extern void fn_800A6CF4(s32, void *, ...);
extern void fn_800A6738(void *, s32, ...);
extern void fn_801F7320(char *, void *, s32, ...);
extern void fn_800A719C(s32, s32);
extern void fn_800A8E6C(s32, s32);
extern void fn_800A8E98(u32, void *, s32);
extern u32 fn_800A8534();
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A0FF0(s32, s32, s32, f32, f32, f32);
extern void fn_6_C1B8(s32, s32, s32, void *);
extern void fn_6_C108(s32, s32, void *);
extern s32 fn_8001C924(s32);
extern s32 fn_8001CAB4(s32);
extern s32 fn_8001C644(s32, s32);
extern s32 fn_8001C51C(s32, s32);

extern const f32 lbl_6_rodata_790;
extern const f32 lbl_6_rodata_794;
extern const f32 lbl_6_rodata_798;
extern const f32 lbl_6_rodata_79C;
extern const f32 lbl_6_rodata_7A0;
extern const f32 lbl_6_rodata_7A4;
extern const f32 lbl_6_rodata_7A8;
extern u8 lbl_6_rodata_7AC[];
extern u8 lbl_6_rodata_7BC[];
extern u8 lbl_6_rodata_7C0[];
extern const f32 lbl_6_rodata_7C4;
extern const f32 lbl_6_rodata_7C8;
extern const f32 lbl_6_rodata_7CC;
extern u8 lbl_6_rodata_7D0[];
extern u8 lbl_6_rodata_7E0[];
extern const f32 lbl_6_rodata_7F0;
extern const f32 lbl_6_rodata_7F4;
extern const f32 lbl_6_rodata_7F8;
extern const f32 lbl_6_rodata_7FC;
extern u8 lbl_6_rodata_800[];
extern u8 lbl_6_rodata_80C[];
extern const f32 lbl_6_rodata_834;
extern u8 lbl_6_rodata_838[];
extern u8 lbl_6_rodata_86C[];
extern const f32 lbl_6_rodata_874;
extern const f32 lbl_6_rodata_878;
extern const f32 lbl_6_rodata_87C;
extern const f32 lbl_6_rodata_880;
extern const f32 lbl_6_rodata_884;
extern u8 lbl_6_rodata_888[];
extern const f32 lbl_6_rodata_894;
extern u8 lbl_6_rodata_898[];
extern const f32 lbl_6_rodata_8A4;
extern const f32 lbl_6_rodata_8A8;
extern const f32 lbl_6_rodata_8AC;
extern const f32 lbl_6_rodata_8B0;
extern const f32 lbl_6_rodata_8B4;
extern u8 lbl_6_rodata_8B8[];
extern u8 lbl_6_rodata_8C4[];
extern u8 lbl_6_rodata_8CC[];

extern s32 lbl_6_data_B68[];
extern s32 lbl_6_data_B7C[];
extern const u8 lbl_802A2D0C[];

void fn_6_E450(u8 *arg0) {
    char sp14[12];
    char sp8[12];
    u8 *slot;
    Elem16 *elem;
    s32 *p68;
    s32 *p7c;
    u8 *ent;
    f32 fv;
    s32 n;
    s32 a;
    s32 b;
    f32 f29;
    s32 i;
    s32 j;
    u8 flag;

    elem = (Elem16 *) (*(u8 **) (*(u8 **) (arg0 + 0x1D4) + 0x10));
    elem[*(s32 *) (arg0 + 0x98)].f8 = 1;
    if (*(s32 *) (arg0 + 0x88) != 1) {
        return;
    }
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794,
                lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
    fn_80180218(0x2000, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8);
    fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C,
                *(f32 *) (arg0 + 0xB8));
    fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_7AC);
    fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C);
    switch (*(u8 *) (arg0 + 0x50)) {
    case 0x4D:
    case 0x4E:
        fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_86C);
        fn_800A70F4(lbl_6_rodata_79C, lbl_6_rodata_79C);
        fn_800A719C(0x1B, 0x37);
        fn_800A6CF4(0x96, &lbl_6_rodata_7BC, fn_8001C924(*(s8 *) (arg0 + 0x2FD)));
        fn_800A70F4(lbl_6_rodata_79C, lbl_6_rodata_79C);
        fn_800A8DF0(lbl_6_rodata_79C, lbl_6_rodata_79C);
        ent = (u8 *) fn_8001CAB4(*(s8 *) (arg0 + 0x2FD));
        a = (s32) lbl_6_rodata_874;
        i = 0;
        do {
            if (i == *(u8 *) (arg0 + 0x301)) {
                fn_800A0FF0(0x10020083, a,
                            (s32) (((f32) i * lbl_6_rodata_87C + lbl_6_rodata_878)
                                   - lbl_6_rodata_7F8),
                            *(f32 *) (arg0 + 0xB4), lbl_6_rodata_880, lbl_6_rodata_79C);
            }
            flag = 0;
            if (!i || *(s8 *) (ent + 0x13) >= 1) {
                flag = 1;
            }
            if (flag) {
                fv = lbl_6_rodata_79C;
            } else {
                fv = lbl_6_rodata_884;
            }
            fn_800A7134(fv, fv, fv, lbl_6_rodata_79C);
            fn_801F7320(sp14, (void *) lbl_6_rodata_888, i + 1);
            fn_6_C1B8(a, (s32) ((f32) i * lbl_6_rodata_87C + lbl_6_rodata_878), 0x96,
                      sp14);
            i++;
        } while (i < 2);
        fn_800A7134(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C);
        fn_800A8E04(lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C, lbl_6_rodata_79C);
        i = 0;
        do {
            j = (4 - i) & ~-((i == 0) & 1);
            fn_800A719C(lbl_6_data_B68[i], lbl_6_data_B7C[i]);
            fn_800A6738((void *) lbl_6_rodata_7C0, fn_8001C644(*(s8 *) (arg0 + 0x2FD), j));
            i++;
        } while (i < 4);
        fn_800A719C(lbl_6_data_B68[4], lbl_6_data_B7C[4]);
        fn_800A6738((void *) lbl_6_rodata_7C0,
                    fn_8001C51C(*(s8 *) (arg0 + 0x2FD), -1));
        if (*(u8 *) (arg0 + 0x301) == 0 || *(s8 *) (ent + 0x13) < 0xA) {
            if (*(u8 *) (arg0 + 0x301) == 0) {
                n = 0;
            } else {
                n = *(s8 *) (ent + 0x13);
            }
            f29 = lbl_6_rodata_894;
            fn_801F7320(sp14, (void *) lbl_6_rodata_838, n + 1);
            fn_6_C1B8(0xCD, 0x62, 0x190, sp14);
            f29 = f29 + lbl_6_rodata_834;
            b = (s32) f29;
            fn_800A8E6C(0xCD, b);
            fn_801F7320(sp14, (void *) lbl_6_rodata_898, n + 1);
            fn_6_C1B8(0xCD, b, 0x190, sp14);
            if (*(u8 *) (arg0 + 0x301) == 1) {
                f29 = f29 + lbl_6_rodata_834;
                f29 = f29 + lbl_6_rodata_834;
                fn_801F7320(sp14, (void *) lbl_6_rodata_800,
                            *(s8 *) (ent + 0x11) + 1);
                b = (s32) f29;
                fn_6_C108(0x115, b, sp14);
                fn_800A8E98(*(u32 *) (arg0 + 0x4C), sp14,
                            ((u32) (1 - *(u8 *) (lbl_802A2D0C + 6))
                             | (u32) (*(u8 *) (lbl_802A2D0C + 6) - 1)) >> 31);
                f29 = lbl_6_rodata_8A4
                      + (lbl_6_rodata_8A8
                         + (lbl_6_rodata_8AC + (f32) fn_800A8534()));
                fn_800A1160(0x1002007B, (s32) f29, b, lbl_6_rodata_79C);
                fn_800A719C((s32) (lbl_6_rodata_8B0 + f29), b);
                fn_800A6738((void *) lbl_6_rodata_7C0, *(s8 *) (ent + 0x12));
            }
        } else {
            f29 = lbl_6_rodata_894;
            fn_6_C1B8(0xCD, a = (s32) lbl_6_rodata_8B4;   /* once, before the first call that uses it */, 0x190, &lbl_6_rodata_8B8);
            f29 = f29 + lbl_6_rodata_834;
            fn_801F7320(sp14, (void *) lbl_6_rodata_800,
                        *(s8 *) (ent + 0x11) + 1);
            fn_6_C1B8(0xCD, (s32) f29, 0x190, sp14);
            f29 = f29 + lbl_6_rodata_834;
            fn_800A1160(0x1002007B, 0x174, (s32) f29, lbl_6_rodata_79C);
            fn_800A719C(0x196, (s32) f29);
            fn_800A6738((void *) lbl_6_rodata_7C0, *(s8 *) (ent + 0x12));
        }
        if (*(u8 *) (arg0 + 0x50) != 0x4E) {
            fn_6_C108(0x1B, 0x17B, (void *) (*(u8 *) (arg0 + 0x301) == 0
                                                  ? lbl_6_rodata_8C4
                                                  : lbl_6_rodata_8CC));
        }
        break;
    }
    switch (*(s8 *) (arg0 + 0x50)) {
    case 0x4E:
        b = (s32) lbl_6_rodata_7C4;
        fn_800A1160(0x10020081, b, (s32) lbl_6_rodata_7C8, lbl_6_rodata_79C);
        fn_800A719C(b, (s32) lbl_6_rodata_7CC);
        fn_800A6CF4(0xB4, (void *) lbl_6_rodata_7BC,
                    (void *) (*(u8 *) (lbl_802A2D0C + 6) == 1 ? lbl_6_rodata_7D0
                                                              : lbl_6_rodata_7E0));
        fn_800A1160(0x10020083, (s32) lbl_6_rodata_7F0,
                    (s32) ((lbl_6_rodata_7F4
                            + (f32) (*(u8 *) (arg0 + 0x303) * 0x24))
                           - lbl_6_rodata_7F8),
                    *(f32 *) (arg0 + 0xB4));
        a = (s32) lbl_6_rodata_7FC;
        i = 0;
        do {
            fn_801F7320(sp8, (void *) lbl_6_rodata_800, i + 1);
            fn_6_C1B8(a, (s32) (lbl_6_rodata_7F4 + (f32) (i * 0x24)), 0xD8, sp8);
            i++;
        } while (i < 3);
        fn_801F7320(sp14, (void *) lbl_6_rodata_80C, *(u8 *) (arg0 + 0x303) + 1);
        fn_6_C108(0x1B, 0x17B, sp14);
        break;
    }
    fn_80177604();
}
