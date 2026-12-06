#include "types.h"

extern void fn_800C25B8(s16);
extern s32 fn_80015AFC(s32);
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_bss_2E4[];
extern s32 lbl_80385AFC[];

void fn_12_1F604(u8 *self) {
    u8 *base = lbl_12_data_D68;
    s16 cur;
    s16 prev;
    s32 n;
    s32 k;
    s32 d;
    s32 v;
    s32 **p;
    s8 *cnt;
    s8 *end;
    s8 *flag;

    cur = *(s16 *) (self + 0x174);
    prev = *(s16 *) (self + 0x176);
    if (cur != prev) {
        switch (cur) {
        case 1:
            flag = (s8 *) lbl_12_bss_2E4;
            if (flag[0] == 0) {
                n = 0;
                k = 0;
                for (; n < *(s8 *) (base + 0x140); k += 2, n++) {
                    fn_800C25B8(*(s16 *) ((u8 *) *(s32 *) (base + 0x128) + k));
                    flag[0] = 1;
                }
            } else {
                d = *(s8 *) (base + 0x148) - *(s8 *) (base + 0x140);
                if (d > 0) {
                    v = ((d * fn_80015AFC(0)) >> 8) + *(s8 *) (base + 0x140);
                    fn_800C25B8(*(s16 *) ((u8 *) *(s32 *) (base + 0x128) + v * 2));
                }
            }
            break;
        case 6:
            if (prev < 6) {
                flag = (s8 *) lbl_12_bss_2E4;
                if (flag[3] == 0) {
                    p = (s32 **) (base + 0x128);
                    cnt = (s8 *) (base + 0x140);
                    n = 0;
                    k = 0;
                    for (; n < cnt[3]; k += 2, n++) {
                        fn_800C25B8(*(s16 *) ((u8 *) p[3] + k));
                        flag[3] = 1;
                    }
                } else {
                    p = (s32 **) (base + 0x128);
                    end = (s8 *) (base + 0x148);
                    cnt = end - 8;
                    d = end[3] - cnt[3];
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + cnt[3];
                        fn_800C25B8(*(s16 *) ((u8 *) p[3] + v * 2));
                    }
                }
            }
            break;
        case 12:
            {
                flag = (s8 *) lbl_12_bss_2E4;
                if (flag[5] == 0) {
                    p = (s32 **) (base + 0x128);
                    cnt = (s8 *) (base + 0x140);
                    n = 0;
                    k = 0;
                    for (; n < cnt[5]; k += 2, n++) {
                        fn_800C25B8(*(s16 *) ((u8 *) p[5] + k));
                        flag[5] = 1;
                    }
                } else {
                    p = (s32 **) (base + 0x128);
                    end = (s8 *) (base + 0x148);
                    cnt = end - 8;
                    d = end[5] - cnt[5];
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + cnt[5];
                        fn_800C25B8(*(s16 *) ((u8 *) p[5] + v * 2));
                    }
                }
            }
            break;
        case 3:
            if (prev != 4) {
                flag = (s8 *) lbl_12_bss_2E4;
                if (flag[1] == 0) {
                    p = (s32 **) (base + 0x128);
                    cnt = (s8 *) (base + 0x140);
                    n = 0;
                    k = 0;
                    for (; n < cnt[1]; k += 2, n++) {
                        fn_800C25B8(*(s16 *) ((u8 *) p[1] + k));
                        flag[1] = 1;
                    }
                } else {
                    p = (s32 **) (base + 0x128);
                    end = (s8 *) (base + 0x148);
                    cnt = end - 8;
                    d = end[1] - cnt[1];
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + cnt[1];
                        fn_800C25B8(*(s16 *) ((u8 *) p[1] + v * 2));
                    }
                }
            }
            break;
        case 7:
            if (prev != 8) {
                flag = (s8 *) lbl_12_bss_2E4;
                if (flag[4] == 0) {
                    p = (s32 **) (base + 0x128);
                    cnt = (s8 *) (base + 0x140);
                    n = 0;
                    k = 0;
                    for (; n < cnt[4]; k += 2, n++) {
                        fn_800C25B8(*(s16 *) ((u8 *) p[4] + k));
                        flag[4] = 1;
                    }
                } else {
                    p = (s32 **) (base + 0x128);
                    end = (s8 *) (base + 0x148);
                    cnt = end - 8;
                    d = end[4] - cnt[4];
                    if (d > 0) {
                        v = ((d * fn_80015AFC(0)) >> 8) + cnt[4];
                        fn_800C25B8(*(s16 *) ((u8 *) p[4] + v * 2));
                    }
                }
            }
            break;
        }
    }
    v = *(s32 *) (self + 0x18C);
    if (v <= 0) {
        if (*(s32 *) (self + 0x194) > 0xB400) {
            fn_800C25B8(0x5CE);
        }
        *(s32 *) (self + 0x18C) = 0x25800;
        return;
    }
    *(s32 *) (self + 0x18C) = v - lbl_80385AFC[0];
}
