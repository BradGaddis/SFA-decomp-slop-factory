#include "types.h"
typedef struct { u8 pad[9]; u8 n; } Hdr;
typedef struct { u8 pad[0x6C]; Hdr *hdr; } Obj;
typedef struct { u32 w[12]; } Blk;

void fn_800D63C8(Obj *a, Blk *src) {
    if (src != NULL) {
        Hdr *h = a->hdr;
        u8 *dst;
        if (h->n != 0) {
            dst = (u8 *)a + h->n;
            dst += 0x6C;
        } else {
            dst = NULL;
        }
        *(Blk *)dst = *src;
        fn_800D5E48(a, src);
    }
}
