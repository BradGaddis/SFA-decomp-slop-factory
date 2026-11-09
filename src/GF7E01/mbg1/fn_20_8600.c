#include "types.h"

extern s32 fn_20_8580(u16);
extern void fn_20_8520(void);
extern u8 lbl_20_bss_18[];
extern u8 lbl_20_data_B388[];

void fn_20_8600(u16 arg0, u8 arg1) {
    u8 *g = lbl_20_bss_18;
    u8 *d = lbl_20_data_B388;
    u8 *p;
    u8 x;
    u8 old;
    u16 v;

    if ((s8) g[0x480] == 0) {
        *(s32 *) (g + 0x47C) = 0;
        g[0x480] = 1;
    }
    (d + 0x60)[arg0] = arg1;
    if (arg0 == 0x23) {
        if (!(arg1 & 2)) {
            p = g + 0x2F4;
            p[0x2D] = 0;
            p[0x2C] = 0;
        }
    } else if (arg0 >= 0x40 && arg0 <= 0x7F) {
        x = (d + 0x60)[arg0];
        g[0x39C + arg0 - 0x40] = x & 0x3F;
    } else {
        switch (arg0) {
        case 0x80:
            p = g + 0x2F4;
            x = (d + 0x60)[0x80];
            old = p[0x2C];
            p[0x2C] = (x >> 7) & 1;
            p[0x2E] = (x >> 6) & 1;
            if (p[0x2C] == 1)
                p[0x2D] = x & 0x3F;
            else
                *(u32 *) (p + 0x28) = ((u32) (*(s32 *) (d + 0x3A8) * ((x & 0x3F) + 1)) >> 4);
            if (p[0x2C] != old)
                *(u32 *) (p + 0x24) = 0;
            break;
        case 0x81:
            break;
        case 0x82:
            v = (u16) ((((d + 0x60)[0x83] & 0xF) << 8) | (d + 0x60)[0x82]);
            p = g + 0x2F4;
            *(u16 *) (p + 0x14) = v;
            *(s32 *) (p + 0x10) = fn_20_8580(v);
            break;
        case 0x83:
            v = (u16) ((((d + 0x60)[0x83] & 0xF) << 8) | (d + 0x60)[0x82]);
            p = g + 0x2F4;
            *(u16 *) (p + 0x14) = v;
            *(s32 *) (p + 0x10) = fn_20_8580(v);
            if ((d + 0x60)[0x83] & 0x80)
                *(s32 *) (p + 4) = 0;
            break;
        case 0x84:
            p = g + 0x2F4;
            x = (d + 0x60)[0x84];
            old = p[0x38];
            p[0x38] = (x >> 7) & 1;
            p[0x3A] = (x >> 6) & 1;
            if (p[0x38] == 1)
                p[0x39] = x & 0x3F;
            else
                *(u32 *) (p + 0x34) = ((u32) (*(s32 *) (d + 0x3A8) * ((x & 0x3F) + 1)) >> 4);
            if (p[0x38] != old)
                *(u32 *) (p + 0x30) = 0;
            break;
        case 0x85:
            p = g + 0x2F4;
            x = (d + 0x60)[0x85];
            p[0x44] = x & 0x7F;
            if (x & 0x40)
                p[0x44] = (x & 0x7F) | 0x80;
            break;
        case 0x86:
            v = (u16) ((((d + 0x60)[0x87] & 0xF) << 8) | (d + 0x60)[0x86]);
            p = g + 0x2F4;
            *(u16 *) (p + 0x1C) = v;
            *(s32 *) (p + 0x18) = fn_20_8580(v);
            break;
        case 0x87:
            p = g + 0x2F4;
            x = (d + 0x60)[0x87];
            v = (u16) (((x & 0xF) << 8) | (d + 0x60)[0x86]);
            old = (x >> 7) & 1;
            *(u16 *) (p + 0x1C) = v;
            *(s32 *) (p + 0x18) = fn_20_8580(v);
            p[0x46] = ((d + 0x60)[0x87] >> 7) & 1;
            if (p[0x46] == 0 && old == 1)
                fn_20_8520();
            if (p[0x46] != 0)
                *(s32 *) (g + 0x47C) = 0;
            *(s32 *) (p + 8) = 0;
            *(s32 *) (p + 0xC) = -1;
            p[0x47] = 0;
            break;
        case 0x88:
            if (*(s32 *) (g + 0x47C) < 0x20) {
                s32 n = *(s32 *) (g + 0x47C);
                s32 m = n + 1;
                *(s32 *) (g + 0x47C) = m;
                g[0x3DC + (n & 0x1F)] = arg1 & 7;
                if (m == 0x20)
                    fn_20_8520();
            }
            break;
        case 0x89:
            p = g + 0x2F4;
            x = (d + 0x60)[0x89];
            p[0x45] = (x >> 7) & 1;
            p[0x43] = (u8) *(u32 *) (d + 0x380 + (x & 3) * 4);
            break;
        case 0x8A:
            p = g + 0x2F4;
            p[0x48] = (d + 0x60)[0x8A];
            break;
        }
    }
}
