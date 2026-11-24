#include "types.h"

extern f32 lbl_6_rodata_A00;
extern const f64 lbl_6_rodata_AA0;
extern const f32 lbl_6_rodata_C58;
extern const f32 lbl_6_rodata_C5C;
extern const f32 lbl_6_rodata_C60;
extern const f32 lbl_6_rodata_CBC;
extern const f32 lbl_6_rodata_CC0;

extern u8 lbl_6_rodata_BB4[];
extern u8 lbl_6_rodata_BAC[];
extern u8 lbl_6_rodata_C38[];
extern u8 lbl_6_rodata_C40[];
extern u8 lbl_6_rodata_C48[];
extern u8 lbl_6_rodata_C54[];
extern u8 lbl_6_rodata_C9C[];
extern u8 lbl_6_rodata_CA4[];
extern u8 lbl_6_rodata_CAC[];
extern u8 lbl_6_rodata_CB4[];
extern u8 lbl_8029E460[];
extern u8 lbl_802A2A4C[];
extern u8 *lbl_6_data_D18;

extern void fn_6_C108(s32, s32, u8 *);
extern void fn_6_C1B8(s32, s32, s32, u8 *);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A6CF4(s32, ...);
extern void fn_800A6738(const char *, ...);
extern void fn_801FA8E4(u8 *, u8 *);
extern s32 fn_801F7320(u8 *, u8 *, ...);
extern s32 fn_800A6FE8(u8 *);
extern s32 fn_8001CC7C(void);
extern void *fn_8001CAB4(s32);

void fn_6_144B0(u8 *p) {
    u8 *tab;
    u8 *rec;
    char buf[16];
    f32 f31;
    s32 max;
    s32 min;
    s32 n;
    s32 b;
    s32 i;
    s32 s;
    s32 temp;
    s8 flag;
    s8 type;

    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                *(f32 *)(p + 0xB8));
    fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_C9C);
    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                lbl_6_rodata_A00);
    fn_6_C108(0x46, 0x36, lbl_6_rodata_CA4);

    switch (*(s8 *)(p + 0x50)) {
    case 0x72:
        max = 0;
        b = 0;
        rec = lbl_8029E460 + 0xDC;
        while (b < fn_8001CC7C()) {
            s32 v = (s8) * (u8 *)(rec + 0x14);
            if (max < v) {
                max = v;
            }
            b++;
            rec += 0x1B4;
        }

        type = *(s8 *)(p + 0x154);
        if (type == max + 2) {
            fn_801FA8E4((u8 *)buf, lbl_6_rodata_CAC);
        } else {
            fn_801F7320((u8 *)buf, lbl_6_rodata_CB4, (s32)type + 1);
        }
        fn_6_C1B8(0xE0, 0x36, 0x146, (u8 *)buf);
        fn_800A1160(0x10020010, 0x108, 0x37, *(f32 *)(p + 0xB4));
        fn_800A1160(0x10020011, 0x1E6, 0x37, *(f32 *)(p + 0xB4));
        fn_6_C108(0x28, 0x6A, lbl_6_rodata_C38);
        fn_6_C108(0xC8, 0x6A, lbl_6_rodata_C40);
        fn_6_C108(0x1E0, 0x6A, lbl_6_rodata_C48);
        fn_800A1160(0x10020084, 0x136, 0x80, *(f32 *)(p + 0xB4));
        fn_800A1160(0x10020085, 0x136, 0x184, *(f32 *)(p + 0xB4));

        min = 0x7FFFFFFF;
        n = 0;
        tab = lbl_802A2A4C;
        flag = 0;

        for (i = 0; i < 0x14; i++) {
            b = (s8) * (u8 *)(tab + (s8) * (u8 *)(p + 0x154) * 0x14 + i);
            if (b < 0) {
                flag = 1;
                n++;
                goto guard;
            }
            rec = fn_8001CAB4(b);
            type = *(s8 *)(p + 0x154);
            if (type == 0) {
                s32 v = *(s32 *)(rec + 0x30);
                if (v < min) {
                    min = v;
                }
                n++;
                goto guard;
            } else if (type == 1) {
                s32 v = *(s32 *)(rec + 0x34);
                if (v < min) {
                    min = v;
                }
                n++;
                goto guard;
            } else if (type == max + 2) {
                u32 v = *(u32 *)(p + 0x170 + b * 4);
                if (v < (u32)min) {
                    min = (s32)v;
                }
                n++;
                goto guard;
            } else {
                s32 v = *(s32 *)(rec + 0x30 + type * 4);
                if (v < min) {
                    min = v;
                }
                n++;
                goto guard;
            }

guard:
            s = (s8) * (u8 *)(p + 0x155);
            if (i < s) {
                continue;
            }
            if (s + 7 <= i) {
                continue;
            }
            {
                f32 f;

                fn_801F7320((u8 *)buf, lbl_6_rodata_C54, n);
                f31 = lbl_6_rodata_C5C * (f32)(i - s) + lbl_6_rodata_C58;
                temp = (s32)f31;
                fn_800A719C(0x28, temp);
                fn_800A6CF4(0x32, buf);
                fn_800A719C(0x64, temp);
                fn_800A6CF4(0x154, lbl_6_rodata_BAC,
                            flag != 0 ? lbl_6_data_D18 : rec);

                if (flag != 0) {
                    fn_801FA8E4((u8 *)buf, lbl_6_data_D18);
                    f = lbl_6_rodata_A00;
                } else {
                    type = *(s8 *)(p + 0x154);
                    if (type == max + 2) {
                        u32 v = *(u32 *)(p + 0x170 + b * 4);
                        u8 c;
                        fn_801F7320((u8 *)buf, lbl_6_rodata_BB4, v);
                        c = ((s8) * (u8 *)(rec + 0x14) == 0) ||
                            (*(u16 *)(rec + 0x62) != 0);
                        if (c != 0) {
                            f = lbl_6_rodata_A00;
                        } else {
                            f = lbl_6_rodata_CBC;
                        }
                    } else {
                        switch (type) {
                        case 0: {
                            u8 c;
                            fn_801F7320((u8 *)buf, lbl_6_rodata_BB4,
                                        *(s32 *)(rec + 0x30));
                            c = ((s8) * (u8 *)(rec + 0x14) == 0) ||
                                (*(u16 *)(rec + 0x62) != 0);
                            if (c != 0) {
                                f = lbl_6_rodata_A00;
                            } else {
                                f = lbl_6_rodata_CBC;
                            }
                            break;
                        }
                        case 1: {
                            u8 c;
                            fn_801F7320((u8 *)buf, lbl_6_rodata_BB4,
                                        *(s32 *)(rec + 0x34));
                            c = ((s8) * (u8 *)(rec + 0x6D) == 0) ||
                                (*(u16 *)(rec + 0x66) != 0);
                            if (c != 0) {
                                f = lbl_6_rodata_A00;
                            } else {
                                f = lbl_6_rodata_CBC;
                            }
                            break;
                        }
                        default: {
                            s32 j = type - 2;
                            fn_801F7320((u8 *)buf, lbl_6_rodata_BB4,
                                        *(s32 *)(rec + 0x38 + j * 4));
                            if (j >= (s8) * (u8 *)(rec + 0x14) ||
                                (*(u16 *)(rec + 0x64) & (1 << j))) {
                                f = lbl_6_rodata_A00;
                            } else {
                                f = lbl_6_rodata_CBC;
                            }
                            break;
                        }
                        }
                    }
                }

                fn_800A7134(f, lbl_6_rodata_A00, lbl_6_rodata_A00,
                            lbl_6_rodata_A00);
                fn_800A719C(
                    (s32)(lbl_6_rodata_C60 - (f32)fn_800A6FE8((u8 *)buf)),
                    temp);
                fn_800A6738((const char *)buf);
                fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00,
                            lbl_6_rodata_A00, lbl_6_rodata_A00);
                fn_800A1160(0x1002007A, 0x230,
                            (s32)(lbl_6_rodata_CC0 + f31), lbl_6_rodata_A00);
            }
        }
        break;
    }
}
