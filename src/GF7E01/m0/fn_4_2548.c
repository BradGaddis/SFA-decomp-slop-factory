#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 lbl_802A6500[];
extern u8 lbl_802A6580[];
extern u8 lbl_802B2900[];

s16 fn_4_343C(void);
s16 fn_4_34A4(void);
s16 fn_4_354C(void);
s16 fn_4_35B4(void);
s16 fn_4_365C(void);
s16 fn_4_36C4(void);
void fn_4_1FC0(void);

void *fn_8003D1D4(void *a, void *b, s32 c, s32 d);
void *memset(void *a, int b, u32 n);

u8 *fn_4_2548(u8 *arg) {
    u8 *p;
    s32 i;

    p = (u8 *)fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    if (p != NULL) {
        *(u8 **)(lbl_802A2B60 + 0x184) = p;
        *(s16 *)(p + 0x38) = fn_4_36C4();
        *(s16 *)(p + 0x3A) = fn_4_365C();
        *(s16 *)(p + 0x3E) = fn_4_35B4();
        *(s16 *)(p + 0x40) = fn_4_354C();
        *(s16 *)(p + 0x44) = fn_4_34A4();
        *(s16 *)(p + 0x46) = fn_4_343C();
        switch (lbl_802A2E54[5]) {
        case 4:
            lbl_802A6580[0xB] = 0;
            break;
        case 5:
            lbl_802A6580[0xB] = 0;
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 0xB; i++) {
                lbl_802A6580[i] = 0;
            }
            lbl_802A6580[0x11] = 0;
            lbl_802A6580[0x12] = 0;
            lbl_802A6580[0x13] = 0;
            lbl_802A6580[0x14] = 0;
            lbl_802A6580[0x15] = 0;
            lbl_802A6580[0x16] = 0;
            break;
        }
        if (*(s16 *)(p + 0x38) + *(s16 *)(p + 0x44) <= 0x80) {
            *(void **)(p + 0x20) = (void *)fn_4_1FC0;
        }
        if (lbl_802A2E54[5] == 7) {
            *(u8 *)(p + 0x4A) = 1;
        }
        memset(lbl_802A6500, 0, 0x80);
    }
    return p;
}
