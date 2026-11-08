#include "types.h"

extern s32 fn_20_62E0(u16);

extern u8 lbl_20_data_B3E8[];
extern u8 lbl_20_data_B4E8[];
extern u8 lbl_20_bss_88[];

void fn_20_6FA0(u16 arg0) {
    u8 b;
    u8 t;
    u8 old;
    u16 v;
    u16 n;
    u8 idx;

    switch ((u16) (arg0 - 4)) {
    case 0:
        b = lbl_20_data_B3E8[4];
        old = lbl_20_bss_88[0x28];
        t = (u8) (((b >> 4) & 1) ^ 1);
        lbl_20_bss_88[0x3c] = (b >> 6) & 3;
        lbl_20_bss_88[0x28] = t;
        *(u32 *) (lbl_20_bss_88 + 0x14) = (b >> 5) & 1;
        if (t == 0) {
            *(u16 *) (lbl_20_bss_88 + 0x2c) = (b << 8) & 0xf00;
            return;
        }
        *(u32 *) (lbl_20_bss_88 + 0x24) = (b & 0xf) + 1;
        if (old != 0) {
            return;
        }
        if (lbl_20_bss_88[0] == 0) {
            return;
        }
        *(u16 *) (lbl_20_bss_88 + 0x2c) = 0xf00;
        *(u32 *) (lbl_20_bss_88 + 0x20) = 0;
        return;
    case 1:
        b = lbl_20_data_B3E8[5];
        *(u32 *) (lbl_20_bss_88 + 0x30) = 0;
        *(u32 *) (lbl_20_bss_88 + 0x34) = (((b >> 4) & 7) + 1) * 2;
        lbl_20_bss_88[0x39] = (b >> 3) & 1;
        lbl_20_bss_88[0x38] = b & 7;
        lbl_20_bss_88[0x3b] = 0;
        lbl_20_bss_88[0x3a] = (b >> 7) & 1;
        return;
    case 2:
        v = *(u16 *) (lbl_20_bss_88 + 0xc);
        n = (u16) (lbl_20_data_B3E8[6] | (v & 0xf00));
        *(u16 *) (lbl_20_bss_88 + 0xc) = n;
        *(u32 *) (lbl_20_bss_88 + 8) = fn_20_62E0(n);
        return;
    case 3:
        v = *(u16 *) (lbl_20_bss_88 + 0xc);
        n = (u16) (lbl_20_data_B3E8[6] | ((lbl_20_data_B3E8[7] << 8) & 0x700));
        *(u16 *) (lbl_20_bss_88 + 0xc) = n;
        *(u32 *) (lbl_20_bss_88 + 8) = fn_20_62E0(n);
        idx = (lbl_20_data_B3E8[7] >> 3) & 0x1f;
        *(u32 *) (lbl_20_bss_88 + 0x18) = lbl_20_data_B4E8[idx];
        *(u32 *) (lbl_20_bss_88 + 0x10) = lbl_20_data_B4E8[idx] * 4;
        *(u32 *) (lbl_20_bss_88 + 4) = 0;
        *(u16 *) (lbl_20_bss_88 + 0x48) = 0;
        *(u16 *) (lbl_20_bss_88 + 0x3e) = 0;
        *(u16 *) (lbl_20_bss_88 + 0x2a) = 0;
        if (((lbl_20_data_B3E8[0x15] >> 1) & 1) != 0) {
            lbl_20_bss_88[0] = 1;
        }
        b = lbl_20_data_B3E8[4];
        if (((b >> 4) & 1) == 0) {
            *(u16 *) (lbl_20_bss_88 + 0x2c) = 0xf00;
        } else {
            *(u16 *) (lbl_20_bss_88 + 0x2c) = (b << 8) & 0xf00;
        }
        *(u32 *) (lbl_20_bss_88 + 0x20) = 0;
        *(u32 *) (lbl_20_bss_88 + 0x30) = 0;
        lbl_20_bss_88[0x3b] = 0;
        lbl_20_bss_88[0x3a] = (lbl_20_data_B3E8[5] >> 7) & 1;
        return;
    }
}
