#include "types.h"

extern f32 lbl_6_rodata_A00;
extern const f64 lbl_6_rodata_AA0;
extern f32 lbl_6_rodata_C50;
extern const f32 lbl_6_rodata_C58;
extern const f32 lbl_6_rodata_C5C;
extern const f32 lbl_6_rodata_C60;

extern u8 lbl_6_rodata_BB4[];
extern u8 lbl_6_rodata_BAC[];
extern u8 lbl_6_rodata_C20[];
extern u8 lbl_6_rodata_C28[];
extern u8 lbl_6_rodata_C30[];
extern u8 lbl_6_rodata_C38[];
extern u8 lbl_6_rodata_C40[];
extern u8 lbl_6_rodata_C48[];
extern u8 lbl_6_rodata_C54[];
extern u8 lbl_6_rodata_C64[];
extern u8 lbl_6_rodata_C70[];
extern u8 lbl_6_rodata_C74[];
extern u8 lbl_80223318[];
extern u8 lbl_802A2D0C[];
extern u8 *lbl_6_data_D18;

extern void fn_6_C108(s32, s32, u8 *);
extern void fn_6_C1B8(s32, s32, s32, u8 *);
extern void fn_800A8E04(f32, f32, f32, f32);
extern void fn_800A8E6C(s32, s32, u8 *);
extern s32 fn_800A8E98(u32, u8 *, u32);
extern void fn_800A8278(s32, s32, s32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A6CF4(s32, ...);
extern void fn_800A6738(const char *, ...);
extern void fn_801FA8E4(u8 *, u8 *);
extern s32 fn_801F7320(u8 *, u8 *, ...);
extern s32 fn_800A6FE8(u8 *);
extern void *fn_8001CAB4(s32);

void fn_6_13858(u8 *p) {
    u8 *base;
    u8 *rec;
    char buf[16];
    char buf2[16];
    char buf3[48];
    f32 f31;
    s32 min;
    s32 n;
    s32 i;
    s32 s;
    s32 temp;
    s32 slot;
    s32 off;
    s32 b;
    s8 flag;
    s8 type;

    fn_800A8E04(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                *(f32 *)(p + 0xB8));
    fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_C20);
    fn_800A8E04(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                lbl_6_rodata_A00);
    fn_6_C108(0x3C, 0x36, lbl_6_rodata_C28);

    switch (*(s8 *)(p + 0x50)) {
    case 0x76:
        slot = (s8)lbl_80223318[(s8) * (u8 *)(p + 0x156) * 0x16];
        off = slot * 4;
        fn_800A8E6C(0xE0, 0x36, lbl_80223318);
        fn_801F7320((u8 *)buf, lbl_6_rodata_C30, (s8) * (u8 *)(p + 0x156) + 1);
        fn_800A8278(0x146,
                    fn_800A8E98(*(u32 *)(p + 0x4C), (u8 *)buf,
                                (u8)lbl_802A2D0C[6] != 1),
                    2);
        fn_800A1160(0x10020010, 0xC8, 0x37, *(f32 *)(p + 0xB4));
        fn_800A1160(0x10020011, 0x226, 0x37, *(f32 *)(p + 0xB4));
        fn_6_C108(0x28, 0x6A, lbl_6_rodata_C38);
        fn_6_C108(0xC8, 0x6A, lbl_6_rodata_C40);
        fn_6_C108(0x1E0, 0x6A, lbl_6_rodata_C48);
        fn_800A1160(0x10020084, 0x136, 0x80, *(f32 *)(p + 0xB4));
        fn_800A1160(0x10020085, 0x136, 0x184, *(f32 *)(p + 0xB4));

        f31 = lbl_6_rodata_C50;
        min = 0x7FFFFFFF;
        base = lbl_80223318;
        flag = 0;
        n = 0;

        for (i = 0; i < 0x14; i++) {
            b = (s8)base[(s8) * (u8 *)(p + 0x156) * 0x16 + i + 2];
            if (b < 0) {
                flag = 1;
                n++;
                goto guard;
            }
            rec = fn_8001CAB4(b);
            type = (s8)lbl_80223318[(s8) * (u8 *)(p + 0x156) * 0x16 + 1];
            switch (type) {
            case 3: {
                s32 v;
                if (*(s32 *)(rec + 0xF4) == 0) {
                    v = 0;
                } else {
                    v = (*(s32 *)(rec + 0xF0 + off) * 100) /
                        *(s32 *)(rec + 0xF4);
                }
                if (v < min) {
                    min = v;
                }
                n++;
                break;
            }
            case 2: {
                f32 f = *(f32 *)(rec + 0xF0 + off);
                if (f < f31) {
                    f31 = f;
                }
                n++;
                break;
            }
            default: {
                s32 v = *(s32 *)(rec + 0xF0 + off);
                if (v < min) {
                    min = v;
                }
                n++;
                break;
            }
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
                s32 v;

                fn_801F7320((u8 *)buf, lbl_6_rodata_C54, n);
                {
                    f32 f = lbl_6_rodata_C5C * (f32)(i - s) + lbl_6_rodata_C58;
                    temp = (s32)f;
                }
                fn_800A719C(0x28, temp);
                fn_800A6CF4(0x32, buf);
                fn_800A719C(0x64, temp);
                fn_800A6CF4(0x154, lbl_6_rodata_BAC,
                            flag != 0 ? lbl_6_data_D18 : rec);

                if (flag != 0) {
                    fn_801FA8E4((u8 *)buf, lbl_6_data_D18);
                    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00,
                                lbl_6_rodata_A00, lbl_6_rodata_A00);
                    fn_800A719C(
                        (s32)(lbl_6_rodata_C60 - (f32)fn_800A6FE8((u8 *)buf)),
                        temp);
                    fn_800A6738((const char *)buf);
                    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00,
                                lbl_6_rodata_A00, lbl_6_rodata_A00);
                    continue;
                }

                type = (s8)lbl_80223318[(s8) * (u8 *)(p + 0x156) * 0x16 + 1];
                if (type == 3) {
                    if (*(s32 *)(rec + 0xF4) == 0) {
                        v = 0;
                    } else {
                        v = (*(s32 *)(rec + 0xF0 + off) * 100) /
                            *(s32 *)(rec + 0xF4);
                    }
                    type = (s8)lbl_80223318[(s8) * (u8 *)(p + 0x156) * 0x16 + 1];
                    if (type != 0) {
                        switch (type) {
                        case 3:
                            fn_801F7320((u8 *)buf3, lbl_6_rodata_C70, v);
                            break;
                        case 4:
                            fn_801F7320((u8 *)buf3, lbl_6_rodata_C74, v >> 8,
                                        v & 0xFF);
                            break;
                        case 1:
                            fn_801F7320((u8 *)buf3, lbl_6_rodata_BB4, v);
                            break;
                        case 2: {
                            f32 f = *(f32 *)&v;
                            s32 t = (s32)f;
                            fn_801F7320((u8 *)buf3, lbl_6_rodata_C64, t / 3600,
                                        (t / 60) % 60, t % 60);
                            break;
                        }
                        default:
                            break;
                        }
                        fn_800A719C(0x244 - fn_800A6FE8((u8 *)buf3), temp);
                        fn_800A6738((const char *)buf3);
                    }
                } else {
                    v = *(s32 *)(rec + 0xF0 + off);
                    if (type != 0) {
                        switch (type) {
                        case 3:
                            fn_801F7320((u8 *)buf2, lbl_6_rodata_C70, v);
                            break;
                        case 4:
                            fn_801F7320((u8 *)buf2, lbl_6_rodata_C74, v >> 8,
                                        v & 0xFF);
                            break;
                        case 1:
                            fn_801F7320((u8 *)buf2, lbl_6_rodata_BB4, v);
                            break;
                        case 2: {
                            f32 f = *(f32 *)&v;
                            s32 t = (s32)f;
                            fn_801F7320((u8 *)buf2, lbl_6_rodata_C64, t / 3600,
                                        (t / 60) % 60, t % 60);
                            break;
                        }
                        default:
                            break;
                        }
                        fn_800A719C(0x244 - fn_800A6FE8((u8 *)buf2), temp);
                        fn_800A6738((const char *)buf2);
                    }
                }
            }
        }
        break;
    }
}
