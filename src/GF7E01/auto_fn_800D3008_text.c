#include "types.h"

extern void *lbl_80386178;

typedef struct { u8 pad[8]; u16 n; u8 pad2[0xE]; u32 list; } Hdr;

void fn_800D3008(void) {
    Hdr *h;
    u16 n;
    u32 p;
    s32 i;
    u32 nxt;

    h = (Hdr *) lbl_80386178;
    if (h != NULL) {
        n = h->n;
        p = h->list;
        i = 0;
        while (i < (s32) n) {
            nxt = fn_8003C9F8(p);
            if (((u8) M2C_FIELD(p, u8 *, 4) == 0xB) && (M2C_FIELD(p, u8 *, 0x46) & 1)) {
                fn_800D65BC(p);
            }
            p = nxt;
            i++;
        }
    }
}
