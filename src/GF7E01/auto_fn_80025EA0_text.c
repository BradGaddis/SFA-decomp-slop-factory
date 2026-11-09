#include "types.h"

typedef struct {
    u32 p0;
    u32 p4;
    s16 h8;
    s16 hA;
    s16 hC;
} G;

__declspec(section ".data") extern G lbl_802A65A0;
extern void *memset(void *, int, u32);

void fn_80025EA0(void) {
    s32 n;
    s32 i;
    s32 off;

    lbl_802A65A0.hC = 0;
    n = lbl_802A65A0.h8 - 1;
    lbl_802A65A0.hA = n;
    off = n * 0xA0;
    for (i = n; i >= 0; i--) {
        if (((s8 *)lbl_802A65A0.p4)[i] == 0) {
            *(u32 *)(lbl_802A65A0.p0 + off) = 0;
        }
        if (*(u32 *)(lbl_802A65A0.p0 + off) == 0) {
            if (lbl_802A65A0.hA > i) {
                lbl_802A65A0.hA = i;
            }
        } else if (lbl_802A65A0.hC < i) {
            lbl_802A65A0.hC = i;
        }
        off -= 0xA0;
    }
    memset((void *)lbl_802A65A0.p4, 0, lbl_802A65A0.h8);
}
