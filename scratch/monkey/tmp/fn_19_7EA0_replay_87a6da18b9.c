#include "types.h"

extern u8 lbl_19_bss_16C[];
extern u8 lbl_19_data_B388[];

extern void fn_19_7B80(u8);
extern void fn_19_7BE0(void);
extern void fn_19_7CA0(void);

typedef struct {
    u8 pad00[0x10];
    u8 b7 : 1;
    u8 b6 : 1;
    u8 rest : 6;
} Bits;
void fn_19_7EA0(void) {
    u8 *p = lbl_19_bss_16C;
    u8 *d = lbl_19_data_B388;
    Bits *k = (Bits *) (d + 0x60);
    s32 kind;
    u32 i;
    u16 last;
    u32 sh;
    u32 off;
    u32 idx;
    u32 n;

    if (p[0] == 0) {
        goto tail;
    }
    for (i = 0; i < 2; i++) {
        *(u32 *) (p + 4) = *(u32 *) (p + 4) + *(u32 *) (p + 8);
        if (*(u16 *) (p + 4) == *(u16 *) (p + 0x1A)) {
            continue;
        }
        last = *(u16 *) (p + 0x1A);
        sh = last & 7;
        off = (last >> 3) & 0x1FFF;
        if (sh == 0) {
            idx = *(u16 *) (p + 0x18) + off;
            if (idx < 0x2000) {
                *(u8 *) (p + 0x1C) = *(u8 *) ((*(u32 *) (d + 0x3A0)) + idx);
            } else {
                *(u8 *) (p + 0x1C) = *(u8 *) ((*(u32 *) (d + 0x3A4)) + idx - 0x2000);
            }
        }
        fn_19_7B80((*(u8 *) (p + 0x1C) << sh) & 0x80);
        n = *(u32 *) (p + 0x14);
        *(u16 *) (p + 0x1A) = *(u16 *) (p + 4);
        if (n != 0) {
            *(u32 *) (p + 0x14) = n - 1;
        }
        if (*(u32 *) (p + 0x14) != 0) {
            continue;
        }
        kind = k->b6;
        switch (kind) {
        case 0:
            lbl_19_bss_16C[0] = 0;
            if (k->b7) {
                *(u8 *) (p + 0x20) = 1;
            }
            break;
        case 1:
            n = *(u32 *) (p + 0x10);
            *(u16 *) (p + 4) = 0;
            *(u32 *) (p + 0x14) = (n + 1) << 3;
            *(u16 *) (p + 0x1A) = 0;
            break;
        }
    }
tail:
    fn_19_7BE0();
    fn_19_7CA0();
}
