#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern u8 *lbl_80385D68;

void fn_80057218(void * __restrict arg0, void * __restrict *arg1) {
    void *self = arg0;
    u8 *p;
    u8 *q;
    u32 phi;
    s32 type;

    p = (u8 *) *arg1;
    if (p == NULL) {
        return;
    }
    type = *(u8 *) (p + 4);
    phi = 0U;
    if (type != 5) {
        if ((type >= 5) && (type < 8)) {
            q = *(u8 **) (p + 0xF0);
            if ((q != NULL) && (*(s8 *) (q + 0x1FB) == 0)) {
                phi = 1U;
            }
        }
    } else if (*(s8 *) (p + 0x1FB) == 0) {
        phi = 1U;
    }
    if (phi != 0U) {
        *(u8 *) ((u8 *) &lbl_802A2D20 + 0x21) = *(u8 *) ((u8 *) self + 0x2B0);
        *(u8 *) ((u8 *) &lbl_802A2D20 + 0x20) += 1;
    }
}

s32 fn_8005729C(void) {
    return 0;
}

u32 fn_800572A4(u32 self) {
    u32 *p;
    u32 *q;
    s32 i;
    s32 k;

    if (lbl_80385D68 != NULL) {
        p = (u32 *) lbl_80385D68;
        for (k = 0; k < 16; k++) {
            if (p[14 + k] == self) {
                return self;
            }
        }
        for (k = 0; k < 16; k++) {
            q = (u32 *) lbl_80385D68;
            if (q[k + 14] == 0U) {
                *(u32 *) ((u8 *) q + k * 4 + 56) = self;
                q = *(u32 **) ((u8 *) self + 0);
                *(u32 *) ((u8 *) q + 120) = *(u32 *) ((u8 *) lbl_80385D68 + k * 4);
                return (u32) q;
            }
        }
    }
    return self;
}
