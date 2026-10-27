#include "types.h"

typedef struct {
    u32 p0;
    u32 p4;
    u16 h8;
    u16 hA;
    u16 hC;
} G;

__declspec(section ".data") extern G lbl_802A65A0;
extern void *memset(void *, int, u32);

void fn_80025F60(u32 arg0, u32 arg1, u32 arg2) {
    lbl_802A65A0.p4 = arg2;
    lbl_802A65A0.p0 = arg1;
    lbl_802A65A0.h8 = (u16)arg0;
    lbl_802A65A0.hA = 0;
    lbl_802A65A0.hC = 0;
    memset((void *)arg1, 0, arg0 * 0xA0);
    memset((void *)lbl_802A65A0.p4, 0, arg0);
}
