#include "types.h"

extern u8 *lbl_10_bss_0;
extern u8  lbl_10_data_38[];
extern u8  lbl_802A2B60[];
extern s32 lbl_80385194;
extern u32 lbl_80385B74[];
extern u32 lbl_80385BE4;
extern u8  lbl_10_rodata_390[];
extern u8  lbl_10_rodata_3A0[];
extern u8  lbl_10_rodata_3B0[];
extern u8  lbl_10_rodata_3B8[];
extern u8  lbl_10_rodata_3C8[];
extern u8  lbl_10_rodata_3D8[];
extern u8  lbl_10_rodata_3E8[];
extern u8  lbl_10_rodata_3F8[];

extern void fn_8001A8AC(void);
extern void fn_80016FA8(void);
extern void fn_80018960(void);
extern s32  fn_80095208(void);
extern void fn_80067F84(void);
extern void fn_800714F8(void);
extern void fn_80071E58(void);
extern s32  fn_80194654(u8 *, s32, s32, s32, s32);
extern s32  fn_801952E4(void);
extern s32  fn_80195374(s32);
extern void fn_801949DC(s32, s32, s32);
extern void fn_80194930(s32);
extern void fn_801FA8E4(u8 *, u8 *, u8 *);
extern void fn_801FA874(u8 *, u8 *);
extern s32  fn_801776B8(void);
extern void fn_801F75F0(u8 *, ...);
extern s32  fn_8015FFD4(s32);
extern s32  fn_8009F84C(s32);
extern s32  fn_8009F818(s32, s32);
extern void fn_8017B180(s32, s32, s32, s32);
extern void fn_800B0514(s32, s32, u32 *);
extern void fn_800B0074(s32, s32, s32);
extern s32  fn_8017A6CC(void);
extern void fn_80160030(s32);
extern void fn_8001D5B4(s32);
extern void fn_8005F470(u8 *, s32, s32, s32);
extern void fn_80017B84(s32);

s32 fn_10_178(void) {
    u32 spCC[0x10];
    u32 sp8C[0x10];
    u32 sp4C[0x10];
    u32 spC[0x10];
    u32 sp8;
    s32 ret;
    s32 i;
    s32 off;
    s32 r26;
    s32 r27;
    s32 r28;
    s32 v;
    u8 c;

    ret = 0;
    fn_8001A8AC();
    fn_80016FA8();
    fn_80018960();
    fn_80095208();
    fn_80067F84();
    fn_800714F8();
    fn_80071E58();
    fn_80194654(lbl_10_rodata_390, 0, 0, 0, 0);
    c = lbl_10_data_38[(s8)lbl_10_bss_0[0x8A] << 6];
    if ((s8)c >= 0) {
        fn_8001D5B4((s8)(c & 0xFF));
        fn_8005F470(lbl_10_bss_0, lbl_802A2B60[0x13C], 1, 0);
        lbl_802A2B60[0x152] = 1;
        lbl_802A2B60[0x153] = 1;
        lbl_802A2B60[0x13D] = 0;
        lbl_80385194 = 1;
        lbl_802A2B60[0x152] = 1;
        *(u32 *)(lbl_10_bss_0 + 0x23C) = lbl_80385B74[0] + lbl_80385BE4;
    } else {
        lbl_802A2B60[0x13E] = 0xFF;
        fn_80017B84(0);
        fn_80017B84(0x1F);
    }

    {
        u8 *entry = lbl_10_data_38 + ((s8)lbl_10_bss_0[0x8A] << 6);
        r27 = *(s32 *)(entry + 0xC);
        fn_801FA8E4((u8 *)sp8C, lbl_10_rodata_3A0, entry);
        fn_801FA874((u8 *)sp8C, (u8 *)r27);
        fn_801FA874((u8 *)sp8C, lbl_10_rodata_3B0);
        v = fn_80194654((u8 *)sp8C, 1, 0, 0, 0);
        r28 = fn_801952E4();
        fn_80194930(v);
    }
    {
        u8 *entry = lbl_10_data_38 + ((s8)lbl_10_bss_0[0x8A] << 6);
        r27 = *(s32 *)(entry + 0x8);
        fn_801FA8E4((u8 *)spCC, lbl_10_rodata_3A0, entry);
        fn_801FA874((u8 *)spCC, (u8 *)r27);
        fn_801FA874((u8 *)spCC, lbl_10_rodata_3B0);
        v = fn_80194654((u8 *)spCC, 1, 0, 0, 0);
        r27 = fn_801952E4();
        fn_80194930(v);
    }
    *(u32 *)(lbl_10_bss_0 + 0x23C) = fn_8015FFD4(r27 + r28);
    *(u32 *)(lbl_10_bss_0 + 0x244) = *(u32 *)(lbl_10_bss_0 + 0x23C);

    off = 0;
    for (i = 0; i < 2 && ret != -1; i++) {
        switch (i) {
        case 0:
            v = fn_801776B8();
            fn_801F75F0(lbl_10_rodata_3B8, v, v);
            {
                u8 *q = lbl_10_bss_0;
                u8 *entry = lbl_10_data_38 + ((s8)q[0x8A] << 6) + off;
                r28 = *(s32 *)(q + 0x244);
                r26 = *(s32 *)(entry + 0x8);
                fn_801FA8E4((u8 *)sp4C, lbl_10_rodata_3A0, entry);
                fn_801FA874((u8 *)sp4C, (u8 *)r26);
                fn_801FA874((u8 *)sp4C, lbl_10_rodata_3B0);
            }
            if ((r26 = fn_80194654((u8 *)sp4C, 1, 0, 0, 0)) < 0) {
                r27 = 0;
            } else {
                r27 = fn_801952E4();
                fn_801949DC(r26, r28, fn_80195374(r26));
                fn_80194930(r26);
            }
            if ((u32)r27 == 0) {
                ret = -1;
            } else {
                *(u32 *)(lbl_10_bss_0 + 0x240) = *(u32 *)(lbl_10_bss_0 + 0x244) + r27;
                v = fn_801776B8();
                fn_801F75F0(lbl_10_rodata_3C8, v, v);
                if (fn_8009F84C(*(s32 *)(lbl_10_bss_0 + 0x244)) >= 1) {
                    v = fn_8009F818(*(s32 *)(lbl_10_bss_0 + 0x244), 0);
                    if ((u32)v != 0) {
                        fn_8017B180(v, 0, 0, 0xFA);
                    }
                }
            }
            break;
        case 1:
            v = fn_801776B8();
            fn_801F75F0(lbl_10_rodata_3D8, v, v);
            {
                u8 *q = lbl_10_bss_0;
                u8 *entry = lbl_10_data_38 + ((s8)q[0x8A] << 6) + off;
                r28 = *(s32 *)(q + 0x240);
                r26 = *(s32 *)(entry + 0x8);
                fn_801FA8E4((u8 *)spC, lbl_10_rodata_3A0, entry);
                fn_801FA874((u8 *)spC, (u8 *)r26);
                fn_801FA874((u8 *)spC, lbl_10_rodata_3B0);
            }
            if ((r27 = fn_80194654((u8 *)spC, 1, 0, 0, 0)) < 0) {
                r26 = 0;
            } else {
                r26 = fn_801952E4();
                fn_801949DC(r27, r28, fn_80195374(r27));
                fn_80194930(r27);
            }
            if ((u32)r26 == 0) {
                ret = -1;
            } else {
                s32 n;
                s32 n2;
                s32 k;
                s32 o;
                s32 max;
                s32 t;

                v = fn_801776B8();
                fn_801F75F0(lbl_10_rodata_3E8, v, v);
                n = fn_8009F84C(*(s32 *)(lbl_10_bss_0 + 0x240)) - 1;
                *(u32 *)(lbl_10_bss_0 + 0x124) = n;
                max = 0;
                k = 0;
                o = 0;
                while ((u32)k < *(u32 *)(lbl_10_bss_0 + 0x124)) {
                    *(u32 *)(lbl_10_bss_0 + 0x130 + o) =
                        fn_8009F818(*(s32 *)(lbl_10_bss_0 + 0x240), k + 1);
                    fn_800B0514(*(s32 *)(lbl_10_bss_0 + 0x130 + o), 0x186A0, &sp8);
                    if (sp8 > (u32)max) {
                        max = sp8;
                    }
                    o += 4;
                    k++;
                }
                if ((u32)max != 0) {
                    n2 = max << 1;
                    t = fn_8015FFD4(max << 7);
                    *(u32 *)(lbl_10_bss_0 + 0x1F4) = t;
                    if ((u32)t == 0) {
                        return -2;
                    }
                    t = fn_8015FFD4(n2 << 5);
                    *(u32 *)(lbl_10_bss_0 + 0x1F8) = t;
                    if ((u32)t == 0) {
                        fn_80160030(*(s32 *)(lbl_10_bss_0 + 0x1F4));
                        return -3;
                    }
                    o = 0;
                    k = 0;
                    while ((u32)k < *(u32 *)(lbl_10_bss_0 + 0x124)) {
                        fn_800B0074(*(s32 *)(lbl_10_bss_0 + 0x130 + o),
                                    *(s32 *)(lbl_10_bss_0 + 0x1F4), *(s32 *)(lbl_10_bss_0 + 0x1F8));
                        o += 4;
                        k++;
                    }
                    t = fn_8017A6CC();
                    v = fn_801776B8();
                    fn_801F75F0(lbl_10_rodata_3F8, v, t);
                }
                lbl_10_bss_0[0x7E] = 1;
            }
            break;
        }
        off += 4;
    }
    return ret;
}
