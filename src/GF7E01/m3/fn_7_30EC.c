#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 fn_8009F818();
extern u32 fn_8009F84C();
extern u32 fn_8015FFD4();
extern u32 fn_8017AF20();
extern u32 fn_8009F928();
extern u32 fn_8_7CDC();
extern u32 fn_8_68C8();
extern u32 fn_8_4D70();
extern u32 fn_8_4D24();
extern u32 fn_8_4E04();
extern u32 fn_8_4E54();
extern u32 fn_8018CF2C();
extern u32 fn_7_849C();
extern u32 fn_7_83B4();
extern u32 fn_80017B64();
extern u32 fn_800A7208();
extern u32 fn_7_3ACC();
extern u32 fn_7_3AD0();

extern u8 *lbl_7_bss_0;

s32 fn_7_30EC(s32 arg0) {
    u32 sp8[4];
    u8 *g;
    u32 h;
    u32 v;
    u32 n;
    s32 i;
    u32 j;
    u32 k;
    u32 r30;
    u32 r31;

    switch (arg0) {
    case 0:
        g = lbl_7_bss_0;
        r31 = 0x10010000;
        h = M2C_FIELD(g, u32 *, 0x48);
        r30 = fn_8009F818(h, 0);
        M2C_FIELD(g, u32 *, 0xB4) = fn_8009F84C(r30);
        M2C_FIELD(g, u32 *, 0x38) = fn_8015FFD4(M2C_FIELD(g, u32 *, 0xB4) * 4);
        i = 0;
        k = 0;
        for (; i < (s32) M2C_FIELD(g, u32 *, 0xB4); i++) {
            *(u32 *) (M2C_FIELD(g, u32 *, 0x38) + k) = r31;
            fn_8017AF20(fn_8009F818(r30, i), r31++, 1, 0xFA);
            k += 4;
        }
        r30 = fn_8009F818(h, 1);
        n = fn_8009F84C(r30);
        for (j = 0; j < n; j++) {
            fn_8017AF20(fn_8009F818(r30, j), r31++, 1, 0xFA);
        }
        if ((s32) fn_8009F84C(h) >= 3) {
            r30 = fn_8009F818(h, 2);
            n = fn_8009F84C(r30);
            for (j = 0; j < n; j++) {
                fn_8017AF20(fn_8009F818(r30, j), 0, 0, 0xFA);
            }
        }
        break;
    case 1:
        r31 = fn_8009F928(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48));
        M2C_FIELD(lbl_7_bss_0, u32 *, 0x44) = fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48), 0);
        M2C_FIELD(lbl_7_bss_0, u32 *, 0x40) = fn_8015FFD4(0x5000);
        fn_8_7CDC(M2C_FIELD(lbl_7_bss_0, u32 *, 0x40), 0x5000, lbl_7_bss_0);
        g = lbl_7_bss_0;
        M2C_FIELD(g, u32 *, 0x3C) = fn_8_68C8(M2C_FIELD(g, u32 *, 0x44));
        fn_8_4D70(M2C_FIELD(g, u32 *, 0x3C), fn_7_3AD0);
        fn_8_4D24(M2C_FIELD(g, u32 *, 0x3C), fn_7_3ACC);
        fn_8_4E04(M2C_FIELD(g, u32 *, 0x3C));
        M2C_FIELD(lbl_7_bss_0, u32 *, 0x3C) = M2C_FIELD(g, u32 *, 0x3C);
        fn_8_4E54(M2C_FIELD(lbl_7_bss_0, u32 *, 0x3C), M2C_FIELD(lbl_7_bss_0, u32 *, 0x38));
        if (fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48), 2) >= 1U) {
            fn_8018CF2C(fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48), 1),
                        fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48), 2), sp8);
        }
        M2C_FIELD(lbl_7_bss_0, u32 *, 0x2FC) = fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48), 3);
        i = 0;
        j = 0;
        for (; i < 6; i++) {
            v = fn_7_849C(fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x2FC), j));
            if ((s32) v > (s32) M2C_FIELD(lbl_7_bss_0, u32 *, 0xDC)) {
                M2C_FIELD(lbl_7_bss_0, u32 *, 0xDC) = v;
            }
            j += 5;
        }
        g = lbl_7_bss_0;
        fn_7_83B4(lbl_7_bss_0, fn_8009F818(M2C_FIELD(g, u32 *, 0x2FC), 0), M2C_FIELD(g, u32 *, 0xDC));
        M2C_FIELD(lbl_7_bss_0, u32 *, 0x210) = fn_8009F818(M2C_FIELD(lbl_7_bss_0, u32 *, 0x48), 4);
        fn_800A7208(r31 + fn_80017B64());
        M2C_FIELD(lbl_7_bss_0, u8 *, 0xA9) = 1;
        break;
    }
    return 0;
}