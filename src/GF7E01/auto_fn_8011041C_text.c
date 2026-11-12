#include "types.h"

extern u32 lbl_803863F8;
extern u8 lbl_802A2D20[];

s32 fn_8010E49C(u32 arg0);

void fn_8011041C(u32 arg0, u32 *arg1, u32 arg2) {
    u8 *p;
    u32 *it;
    u32 *node;
    s32 cnt;
    s32 n;

    if (lbl_803863F8 == 0) {
        return;
    }
    if ((arg0 & 0xFF) >= 8) {
        return;
    }
    p = lbl_802A2D20 + ((arg0 & 0xFF) << 4) + 0x24;
    p[0] = 0;
    if (fn_8010E49C(arg2) == 0) {
        p[1] = 0;
        p[2] = 0;
        return;
    }
    if (*(s16 *) (p + 4) <= 0) {
        p[1] = 1;
        p[2] = 1;
        return;
    }
    n = 0;
    node = (u32 *) lbl_803863F8;
    if (node == 0) {
        n = -1;
    } else {
        cnt = *(u16 *) ((u8 *) node + 8);
        it = (u32 *) *(u32 *) ((u8 *) node + 0x18);
        if (cnt > 0) {
            do {
                if (node == (u32 *) *(u32 *) ((u8 *) it + 0x10)) {
                    if (*arg1 == *(u32 *) ((u8 *) it + 0x1F4)) {
                        n++;
                    }
                    cnt--;
                }
                it = (u32 *) *(u32 *) ((u8 *) it + 0x18);
            } while (cnt > 0);
        }
    }
    if (n != 0) {
        p[1] = 0;
        p[2] = 1;
        return;
    }
    p[1] = 0;
    p[2] = 0;
}
