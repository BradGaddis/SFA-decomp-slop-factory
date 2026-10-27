#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern void *fn_8003C9F8(void *);

void *fn_8003AC30(u16 arg0) {
    void *p;
    void *q;
    s32 n;
    s32 i;

    p = M2C_FIELD(&lbl_802A2B60, void **, 0x188);
    if (p == NULL) {
        return NULL;
    }
    n = M2C_FIELD(p, u16 *, 8);
    q = M2C_FIELD(p, void **, 0x18);
    i = 0;
    while (i < n) {
        if ((M2C_FIELD(q, u8 *, 5) & 0x10) && (s32) M2C_FIELD(q, u8 *, 0xE6) == (s32) arg0) {
            return q;
        }
        q = fn_8003C9F8(q);
        i++;
    }
    return NULL;
}
