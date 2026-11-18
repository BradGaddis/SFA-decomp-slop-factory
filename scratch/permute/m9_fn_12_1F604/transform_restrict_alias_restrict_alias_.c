#include "types.h"

extern void fn_800C25B8(s16);
extern s32 fn_80015AFC(s32);
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_bss_2E4[];
extern s32 lbl_80385AFC;

void fn_12_1F604(u8 * __restrict self) {
    u8 *self_ = self;
    u8 *base = lbl_12_data_D68;
    s16 cur;
    s16 prev;
    u8 *flag;
    u8 *q;
    u8 *r;
    u8 *e;
    s32 k;
    s32 n;
    s32 d;
    s32 v;

    cur = *(s16 *) (self_ + 0x174);
    prev = *(s16 *) (self_ + 0x176);
    if (cur != prev) {
        switch (cur) {
        case 1:
            flag = lbl_12_bss_2E4;
            if (*(s8 *) flag == 0) {
                n = 0;
                k = 0;
                for (; n < (s8) *(base + 0x140); k += 2, n++) {
                    fn_800C25B8(*(s16 *) (*(s32 *) (base + 0x128) + k));
                    *flag = 1;
                }
            } else {
                d = (s8) *(base + 0x148) - (s8) *(base + 0x140);
                if (d > 0) {
                    v = ((d * fn_80015AFC(0)) >> 8) + (s8) *(base + 0x140);
                    fn_800C25B8(*(s16 *) (*(s32 *) (base + 0x128) + v * 2));
                }
            }
            break;
        case 6:
            if (prev < 6) {
                q = base + 0x128;
                r = base + 0x140;
                e = base + 0x148;
                flag = lbl_12_bss_2E4 + 3;
                if (*(s8 *) flag == 0) {
                    n = 0;
                    k = 0;
                    for (; n < (s8) *(r + 3); k += 2, n++) {
                        fn_800C25B8(*(s16 *) (*(s32 *) (q + 0xC) + k));
                        *flag = 1;
                    }
                } else {
                    d = (s8) *(e + 3) - (s8) *(r + 3);
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + (s8) *(r + 3);
                        fn_800C25B8(*(s16 *) (*(s32 *) (q + 0xC) + v * 2));
                    }
                }
            }
            break;
        case 12:
            q = base + 0x128;
            r = base + 0x140;
            e = base + 0x148;
            flag = lbl_12_bss_2E4 + 5;
            if (*(s8 *) flag == 0) {
                n = 0;
                k = 0;
                for (; n < (s8) *(r + 5); k += 2, n++) {
                    fn_800C25B8(*(s16 *) (*(s32 *) (q + 0x14) + k));
                    *flag = 1;
                }
            } else {
                d = (s8) *(e + 5) - (s8) *(r + 5);
                if (d > 0) {
                    v = ((d * fn_80015AFC(0)) >> 8) + (s8) *(r + 5);
                    fn_800C25B8(*(s16 *) (*(s32 *) (q + 0x14) + v * 2));
                }
            }
            break;
        case 3:
            if (prev != 4) {
                q = base + 0x128;
                r = base + 0x140;
                e = base + 0x148;
                flag = lbl_12_bss_2E4 + 1;
                if (*(s8 *) flag == 0) {
                    n = 0;
                    k = 0;
                    for (; n < (s8) *(r + 1); k += 2, n++) {
                        fn_800C25B8(*(s16 *) (*(s32 *) (q + 4) + k));
                        *flag = 1;
                    }
                } else {
                    d = (s8) *(e + 1) - (s8) *(r + 1);
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + (s8) *(r + 1);
                        fn_800C25B8(*(s16 *) (*(s32 *) (q + 4) + v * 2));
                    }
                }
            }
            break;
        case 7:
            if (prev != 8) {
                q = base + 0x128;
                r = base + 0x140;
                e = base + 0x148;
                flag = lbl_12_bss_2E4 + 4;
                if (*(s8 *) flag == 0) {
                    n = 0;
                    k = 0;
                    for (; n < (s8) *(r + 4); k += 2, n++) {
                        fn_800C25B8(*(s16 *) (*(s32 *) (q + 0x10) + k));
                        *flag = 1;
                    }
                } else {
                    d = (s8) *(e + 4) - (s8) *(r + 4);
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + (s8) *(r + 4);
                        fn_800C25B8(*(s16 *) (*(s32 *) (q + 0x10) + v * 2));
                    }
                }
            }
            break;
        }
    }
    v = *(s32 *) (self_ + 0x18C);
    if (v <= 0) {
        if (*(s32 *) (self_ + 0x194) > 0xB400) {
            fn_800C25B8(0x5CE);
        }
        *(s32 *) (self_ + 0x18C) = 0x25800;
        return;
    }
    *(s32 *) (self_ + 0x18C) = v - lbl_80385AFC;
}
