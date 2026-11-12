#include "types.h"

extern void fn_19_7B80();
extern void fn_19_7BE0();
extern void fn_19_7CA0();

extern u8 lbl_19_bss_16C;
extern u8 lbl_19_data_B388;

void fn_19_7EA0(void) {
    u8 *d = &lbl_19_data_B388;
    u8 *b = &lbl_19_bss_16C;
    u8 *e;
    u32 i;

    if (b[0] != 0) {
        i = 0;
        e = d + 0x60;
        while (i < 2) {
            u16 cur;
            u32 t3;
            u32 v;

            cur = *(u16 *)(b + 0x1A);
            *(u32 *)(b + 4) = *(u32 *)(b + 4) + *(u32 *)(b + 8);
            if (*(u16 *)(b + 4) != cur) {
                s32 k = cur & 7;
                u32 idx;

                t3 = (cur >> 3) & 0x1FFF;
                if (k == 0) {
                    idx = *(u16 *)(b + 0x18) + t3;
                    if (idx < 0x2000) {
                        b[0x1C] = *(u8 *)(*(u32 *)(d + 0x3A0) + idx);
                    } else {
                        u8 *q = (u8 *)*(u32 *)(d + 0x3A4);

                        b[0x1C] = q[idx - 0x2000];
                    }
                }
                fn_19_7B80((b[0x1C] << k) & 0x80);
                v = *(u32 *)(b + 0x14);
                *(u16 *)(b + 0x1A) = *(u16 *)(b + 4);
                if (v != 0) {
                    *(u32 *)(b + 0x14) = v - 1;
                }
                if (*(u32 *)(b + 0x14) == 0) {
                    u8 t = e[0x10];

                    switch ((t >> 6) & 1) {
                    case 0:
                        lbl_19_bss_16C = 0;
                        if (((t >> 7) & 1U) == 1U) {
                            b[0x20] = 1;
                        }
                        break;
                    case 1: {
                        u32 w = *(u32 *)(b + 0x10);

                        w = (w + 1) << 3;
                        *(u16 *)(b + 4) = 0;
                        *(u16 *)(b + 0x1A) = 0;
                        *(u32 *)(b + 0x14) = w;
                        break;
                    }
                    }
                }
            }
            i++;
        }
    }
    fn_19_7BE0();
    fn_19_7CA0();
}
