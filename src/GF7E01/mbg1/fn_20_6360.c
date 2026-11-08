#include "types.h"

s32 fn_20_61E0(u16);
s32 fn_20_6260(u16);

extern u8 lbl_20_bss_18[];
extern u8 lbl_20_data_B3E8[];
extern u8 lbl_20_data_B78C[];

void fn_20_6360(s32 arg0, u8 arg1) {
    u8 *base;
    u16 v;
    volatile u8 *obj;
    volatile u8 *src;
    s32 bit;
    s32 kind;

    base = lbl_20_bss_18;
    v = arg0 - 0xC0;
    if (v <= 3) {
        obj = base + 0x178;
        kind = 0;
        src = lbl_20_data_B3E8 + 0xC0;
    } else if (v <= 7) {
        obj = base + 0x1C4;
        kind = 1;
        src = lbl_20_data_B3E8 + 0xC4;
    } else {
        obj = base + 0x210;
        kind = 2;
        src = lbl_20_data_B3E8 + 0xC8;
    }

    if (v == 0x15) {
        if (!(arg1 & 1)) {
            base[0x178] = 0;
        }
        if (!(arg1 & 2)) {
            base[0x1C4] = 0;
        }
        if (!(arg1 & 4)) {
            base[0x210] = 0;
        }
        return;
    }

    switch (v & 3) {
    case 0:
        obj[0x3C] = (src[0] >> 4) & 7;
        obj[0x28] = (src[0] >> 7) & 1;
        obj[0x1C] = lbl_20_data_B78C[src[0] & 0xF];
        obj[0x1D] = src[0] & 0xF;
        *(u16 *)(obj + 0x2A) = obj[0x1D];
        if (kind == 2) {
            *(u32 *)(obj + 0x24) = ((obj[0x3C] * 0x10) & 0x30) | *(u16 *)(obj + 0x2A);
            obj[0x1C] = (u8)((*(u32 *)(obj + 0x24) * 7) / 3);
            if (obj[0x1C] >= 0x7F) {
                obj[0x1C] = 0x7F;
            }
        }
        break;

    case 2:
        *(u16 *)(obj + 0xC) = ((src[3] & 0xF) << 8) | src[2];
        if (kind == 2) {
            *(s32 *)(obj + 8) = fn_20_61E0(*(u16 *)(obj + 0xC));
        } else {
            *(s32 *)(obj + 8) = fn_20_6260(*(u16 *)(obj + 0xC));
        }
        break;

    case 3:
        *(u16 *)(obj + 0xC) = ((src[3] & 0xF) << 8) | src[2];
        if (kind == 2) {
            *(s32 *)(obj + 8) = fn_20_61E0(*(u16 *)(obj + 0xC));
        } else {
            *(s32 *)(obj + 8) = fn_20_6260(*(u16 *)(obj + 0xC));
        }
        if (obj[0] == 0 && *(u16 *)(obj + 0x3E) == 0) {
            *(s32 *)(obj + 4) = 0;
        }
        if (kind == 0) {
            bit = lbl_20_data_B3E8[0xD5] & 1;
        }
        if (kind == 1) {
            bit = (lbl_20_data_B3E8[0xD5] >> 1) & 1;
        }
        if (kind == 2) {
            bit = (lbl_20_data_B3E8[0xD5] >> 2) & 1;
        }
        if ((u8)bit == 1 && ((src[3] >> 7) & 1)) {
            obj[0] = 1;
        } else {
            obj[0] = 0;
        }
        *(u16 *)(obj + 0x2A) = obj[0x1D];
        *(s32 *)(obj + 0x20) = 0;
        break;
    }
}
