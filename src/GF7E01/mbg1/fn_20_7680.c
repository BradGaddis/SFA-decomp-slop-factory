#include "types.h"

extern s32 fn_20_7660(u16);
extern u8 lbl_20_bss_120[];
extern u8 lbl_20_bss_38C[];
extern u8 lbl_20_data_B388[];
extern f32 lbl_20_rodata_124[];

void fn_20_7680(u16 arg0) {
    u8 *d = lbl_20_data_B388;

    switch (arg0) {
    case 12: {
        u8 *p = d + 0x60;
        u8 x = p[0x0C];
        u8 nv = (((x >> 4) & 1) ^ 1);
        u8 old = lbl_20_bss_120[0x28];
        f32 f = lbl_20_rodata_124[0] * *(f32 *) (d + 0x3C0 + ((x << 2) & 0x3C));
        s32 fi = (s32) f;
        *(s32 *) (lbl_20_bss_120 + 0x14) = (x >> 5) & 1;
        lbl_20_bss_120[0x28] = nv;
        lbl_20_bss_120[0x1D] = (u8) fi;
        if (nv == 0) {
            lbl_20_bss_120[0x1C] = (u8) fi;
            break;
        }
        *(s32 *) (lbl_20_bss_120 + 0x24) = (x & 0xF) + 1;
        if (old == 0) {
            *(u16 *) (lbl_20_bss_120 + 0x2A) = 15;
            *(s32 *) (lbl_20_bss_120 + 0x20) = 0;
        }
        break;
    }
    case 14: {
        u8 *p = d + 0x60;
        u8 x = p[0x0E];
        u16 v = x & 0xF;
        *(u16 *) (lbl_20_bss_120 + 0xC) = v;
        if (((x >> 7) & 1) == 1) {
            *(u16 *) (lbl_20_bss_120 + 0xC) = v + 0x10;
            *(s32 *) (d + 0x478) = 0x40;
            *(s32 *) (d + 0x474) = 1;
        } else {
            *(s32 *) (d + 0x478) = 0x4000;
        }
        {
            u16 idx = *(u16 *) (lbl_20_bss_120 + 0xC) & 0xF;
            *lbl_20_bss_38C = *(u8 *) (d + 0x1E0 + idx);
            *(s32 *) (lbl_20_bss_120 + 8) = fn_20_7660(idx);
        }
        break;
    }
    case 15: {
        u8 *p = d + 0x60;
        u8 x = p[0x0E];
        u16 v = x & 0xF;
        u16 idx;
        *(u16 *) (lbl_20_bss_120 + 0xC) = v;
        if (((x >> 7) & 1) == 1) {
            *(u16 *) (lbl_20_bss_120 + 0xC) = v + 0x10;
            *(s32 *) (d + 0x478) = 0x40;
            *(s32 *) (d + 0x474) = 1;
        } else {
            *(s32 *) (d + 0x478) = 0x4000;
        }
        idx = *(u16 *) (lbl_20_bss_120 + 0xC) & 0xF;
        *lbl_20_bss_38C = *(u8 *) (d + 0x1E0 + idx);
        *(s32 *) (lbl_20_bss_120 + 8) = fn_20_7660(idx);
        {
            u16 i2 = (d[0x60 + 0x0F] >> 3) & 0x1F;
            u8 val = *(u8 *) (d + 0x160 + i2);
            *(s32 *) (lbl_20_bss_120 + 0x18) = val;
            *(s32 *) (lbl_20_bss_120 + 0x10) = val * 4;
            if ((d[0x60 + 0x15] >> 3) & 1)
                lbl_20_bss_120[0] = 1;
        }
        if (((d[0x60 + 0x0C] >> 4) & 1) == 0) {
            lbl_20_bss_120[0x1C] = (u8) (s32) (lbl_20_rodata_124[0] * *(f32 *) (d + 0x3FC));
        } else {
            lbl_20_bss_120[0x1C] = lbl_20_bss_120[0x1D];
        }
        *(u16 *) (lbl_20_bss_120 + 0x2A) = 15;
        *(s32 *) (lbl_20_bss_120 + 0x20) = 0;
        break;
    }
    }
}
