#include "types.h"

typedef struct {
    u8 pad00[0x3C];
    s32 f3C;
    s32 f40;
    u8 pad44[4];
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
} Entry;

extern Entry lbl_803358E8[];
extern void fn_80194D08(s32, Entry *);
extern s32 fn_80197260(s32, void *, s32, s32);
extern s32 DVDReadAsyncPrio(Entry *, void *, s32, s32, void *, s32);

s32 fn_80194EF4(s32 idx, void *addr, s32 len, s32 a3, s32 a4) {
    s32 ret;

    if (idx < 0 || idx >= 0x10) {
        return -1;
    }
    if (lbl_803358E8[idx].f3C == -1) {
        return -1;
    }
    lbl_803358E8[idx].f4C = a3;
    lbl_803358E8[idx].f50 = a4;
    switch (lbl_803358E8[idx].f58) {
    case 0:
    case 1:
    case 4:
        len &= ~0x1F;
        if (len == 0) {
            return -1;
        }
        if (lbl_803358E8[idx].f54 == 1) {
            return -1;
        }
        lbl_803358E8[idx].f54 = 1;
        if (!DVDReadAsyncPrio(&lbl_803358E8[idx], addr, len, lbl_803358E8[idx].f48,
                              fn_80194D08, lbl_803358E8[idx].f40)) {
            return -1;
        }
        return idx;
    case 2:
    case 3:
        ret = fn_80197260(idx, addr, len, lbl_803358E8[idx].f48);
        if (ret < 0) {
            return ret;
        }
        lbl_803358E8[idx].f54 = 1;
        return ret;
    default:
        return idx;
    }
}
