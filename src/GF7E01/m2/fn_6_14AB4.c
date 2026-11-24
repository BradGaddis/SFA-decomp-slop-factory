#include "types.h"

extern f32 lbl_6_rodata_A00;
extern const f64 lbl_6_rodata_AA0;
extern const f32 lbl_6_rodata_C58;
extern const f32 lbl_6_rodata_C5C;
extern const f32 lbl_6_rodata_C60;
extern const f32 lbl_6_rodata_CBC;
extern const f32 lbl_6_rodata_CC0;

extern u8 lbl_6_rodata_BB4[];
extern u8 lbl_6_rodata_C40[];
extern u8 lbl_6_rodata_C8C[];
extern u8 lbl_6_rodata_CAC[];
extern u8 lbl_6_rodata_CB4[];
extern u8 lbl_6_rodata_CC4[];
extern u8 lbl_6_rodata_CCC[];
extern u8 lbl_6_rodata_CD4[];
extern u8 lbl_6_rodata_CDC[];

extern void fn_6_C108(s32, s32, u8 *);
extern void fn_6_C1B8(s32, s32, s32, u8 *);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A6CF4(s32, s32, ...);
extern void fn_800A6738(const char *, ...);
extern void fn_801FA8E4(u8 *, u8 *);
extern s32 fn_801F7320(char *, const char *, ...);
extern s32 fn_800A6FE8(s8 *);
extern s32 fn_8001CC7C(void);
extern s32 fn_8001C924(s32);
extern void *fn_8001CAB4(s32);

void fn_6_14AB4(u8 *p) {
    u8 *q;
    char buf[16];
    char buf2[16];
    f32 f26;
    f32 f25;
    f32 f24;
    s32 i;
    s32 j;
    s32 m;
    s32 n;
    s32 sum;
    s32 val;
    u8 c;

    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                *(f32 *)(p + 0xB8));
    fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_CC4);
    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                lbl_6_rodata_A00);
    fn_6_C108(0x46, 0x36, lbl_6_rodata_C40);

    if (fn_8001CC7C() == 0) {
        return;
    }

    switch (*(u8 *)(p + 0x50)) {
    case 0x70:
        fn_800A719C(0x168, 0x36);
        fn_800A6CF4(0xA0, fn_8001C924((s32)(s8) * (u8 *)(p + 0x151)));
        if (fn_8001CC7C() >= 2) {
            fn_800A1160(0x10020010, 0x14A, 0x37, *(f32 *)(p + 0xB4));
            fn_800A1160(0x10020011, 0x208, 0x37, *(f32 *)(p + 0xB4));
        }
        fn_6_C1B8(0x1E, 0x6A, 0x168, lbl_6_rodata_C8C);
        fn_6_C1B8(0x19C, 0x6A, 0xC2, lbl_6_rodata_CCC);

        q = fn_8001CAB4((s32)(s8) * (u8 *)(p + 0x151));

        if ((s8) * (u8 *)(p + 0x152) > 0) {
            fn_800A1160(0x10020084, 0xBE, 0x80, *(f32 *)(p + 0xB4));
        }
        if ((s32)((s8) * (u8 *)(p + 0x152) + 7) <
            (s32)((s8) * (u8 *)(q + 0x14) + 3)) {
            fn_800A1160(0x10020085, 0xBE, 0x184, *(f32 *)(p + 0xB4));
        }

        j = (s32)(s8) * (u8 *)(p + 0x152) + 1;

        for (i = 0;
             i < (((s8) * (u8 *)(q + 0x14) + 3) > 7
                      ? 7
                      : ((s8) * (u8 *)(q + 0x14) + 3));
             i++) {
            if (j == 1) {
                fn_801FA8E4((u8 *)buf2, lbl_6_rodata_CD4);
                fn_801F7320(buf, (const char *)lbl_6_rodata_BB4,
                            *(s32 *)(q + 0x30));
                f25 = (f32)fn_800A6FE8((s8 *)buf);
                c = ((s8) * (u8 *)(q + 0x14) == 0) ||
                    (*(u16 *)(q + 0x62) != 0);
                if (c != 0) {
                    f24 = lbl_6_rodata_A00;
                } else {
                    f24 = lbl_6_rodata_CBC;
                }
            } else if (j == 2) {
                fn_801FA8E4((u8 *)buf2, lbl_6_rodata_CDC);
                fn_801F7320(buf, (const char *)lbl_6_rodata_BB4,
                            *(s32 *)(q + 0x34));
                f25 = (f32)fn_800A6FE8((s8 *)buf);
                c = ((s8) * (u8 *)(q + 0x6D) == 0) ||
                    (*(u16 *)(q + 0x66) != 0);
                if (c != 0) {
                    f24 = lbl_6_rodata_A00;
                } else {
                    f24 = lbl_6_rodata_CBC;
                }
            } else if (j == (s32)(s8) * (u8 *)(q + 0x14) + 3) {
                fn_801FA8E4((u8 *)buf2, lbl_6_rodata_CAC);
                n = (s32)(s8) * (u8 *)(q + 0x14);
                sum = 0;
                for (m = sum; m < n; m++) {
                    sum += *(s32 *)(q + 0x38 + m * 4);
                }
                fn_801F7320(buf, (const char *)lbl_6_rodata_BB4, sum);
                f25 = (f32)fn_800A6FE8((s8 *)buf);
                c = ((s8) * (u8 *)(q + 0x14) == 0) ||
                    (*(u16 *)(q + 0x64) != 0);
                if (c != 0) {
                    f24 = lbl_6_rodata_A00;
                } else {
                    f24 = lbl_6_rodata_CBC;
                }
            } else {
                fn_801F7320(buf2, (const char *)lbl_6_rodata_CB4, j);
                fn_801F7320(buf, (const char *)lbl_6_rodata_BB4,
                            *(s32 *)(q + 0x2C + j * 4));
                f25 = (f32)fn_800A6FE8((s8 *)buf);
                if (*(u16 *)(q + 0x64) & (1 << (j - 3))) {
                    f24 = lbl_6_rodata_A00;
                } else {
                    f24 = lbl_6_rodata_CBC;
                }
            }

            f26 = lbl_6_rodata_C5C * (f32)i + lbl_6_rodata_C58;
            val = (s32)f26;
            fn_6_C1B8(0x1E, val, 0x172, (u8 *)buf2);
            fn_800A7134(f24, lbl_6_rodata_A00, lbl_6_rodata_A00,
                        lbl_6_rodata_A00);
            fn_800A719C((s32)(lbl_6_rodata_C60 - f25), val);
            fn_800A6738((const char *)buf);
            fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                        lbl_6_rodata_A00);
            fn_800A1160(0x1002007A, 0x230, (s32)(lbl_6_rodata_CC0 + f26),
                        lbl_6_rodata_A00);
            j++;
        }
        break;
    default:
        break;
    }
}
