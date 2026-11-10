#include "types.h"

typedef struct {
    u8 pad0[0x48];
    u32 flags;
    u8 pad1[0x8];
    s32 count;
    u8 *list;
} Header;

extern Header lbl_8036AAAC;
extern u32 fn_801B7670(void *);
extern u32 fn_801BE2EC(void);

u32 fn_801B788C(void) {
    register u32 i;
    register u8 *p;
    u8 *e;
    s32 n;
    u32 r;

    e = lbl_8036AAAC.list;
    n = lbl_8036AAAC.count;
    for (; n > 0; n--) {
        if (M2C_FIELD(e, s32 *, 0x188) == 1) {
            goto found;
        }
        if (M2C_FIELD(e, s32 *, 0x188) != 1) {
            e += 0x1380;
        }
    }
    e = NULL;
found:
    r = (u32)e;
    if (e == 0) {
        return 0;
    }
    if (lbl_8036AAAC.flags & 0x10000000) {
        p = e;
        for (i = 0; i < 0x1380; i += 0x20) {
            asm {
                dcbi p, i
                dcbz_l p, i
            }
        }
    }
    r = fn_801B7670((void *)r);
    M2C_FIELD(r, u32 *, 0x1330) = fn_801BE2EC();
    return r;
}
