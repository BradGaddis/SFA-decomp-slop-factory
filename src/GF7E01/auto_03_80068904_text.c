#include "types.h"

extern u8 lbl_802A2B60[];
extern const f32 lbl_80387E04;

void fn_80068904(u8 *arg0) {
    u8 *p;
    u8 *q;
    s16 tag;
    s32 i;
    f32 *fp;
    f32 f;

    if (arg0 == NULL) {
        return;
    }
    *(u32 *) (arg0 + 0x0) += (u32) arg0;
    *(u32 *) (arg0 + 0x4) += (u32) arg0;
    *(u32 *) (arg0 + 0x8) += (u32) arg0;
    *(u32 *) (arg0 + 0x10) += (u32) arg0;
    *(u32 *) (arg0 + 0x14) += (u32) arg0;
    *(u32 *) (arg0 + 0x18) += (u32) arg0;
    *(u32 *) (arg0 + 0x1C) += (u32) arg0;
    *(u32 *) (arg0 + 0xC) += (u32) arg0;

    p = (u8 *) *(u32 *) (arg0 + 0xC);
    while ((tag = *(s16 *) p) != 0) {
        if (tag == 3) {
            q = (u8 *) *(u32 *) (arg0 + 8) + *(s16 *) (p + 2) * 0x30;
            if (*(u32 *) (q + 0x14) != 0) {
                *(u32 *) (q + 0x14) += (u32) arg0;
            }
            if (*(u32 *) (q + 0x18) != 0) {
                *(u32 *) (q + 0x18) += (u32) arg0;
            }
            if (*(u32 *) (q + 0x1C) != 0) {
                *(u32 *) (q + 0x1C) += (u32) arg0;
            }
            if (*(u32 *) (q + 0x20) != 0) {
                *(u32 *) (q + 0x20) += (u32) arg0;
            }
        }
        *(u32 *) (p + 4) += (u32) arg0;
        p += 8;
    }

    p = (u8 *) *(u32 *) (arg0 + 0x14);
    while (*(s16 *) p >= 0) {
        *(u32 *) (p + 4) += (u32) arg0;
        p += 0xC;
    }
    p = (u8 *) *(u32 *) (arg0 + 0x18);
    while (*(s16 *) p >= 0) {
        *(u32 *) (p + 0x54) += (u32) arg0;
        p += 0x58;
    }
    if (*(u8 *) (lbl_802A2B60 + 0x13C) != 0x2D) {
        return;
    }
    if (*(u8 *) (lbl_802A2B60 + 0x153) < 4) {
        return;
    }
    fp = (f32 *) *(u32 *) (arg0 + 4);
    f = lbl_80387E04;
    for (i = 0; i < *(s16 *) (arg0 + 0x26); i++) {
        fp[2] *= f;
        fp += 6;
    }
    f = lbl_80387E04;
    for (i = 0; i < *(s16 *) (arg0 + 0x28); i++) {
        fp[2] *= f;
    }
}
