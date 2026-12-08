#include "types.h"

typedef struct Entry {
    u8 _00[0x3C];
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
} Entry;

extern Entry lbl_803358E8[];
s32 fn_8013C790(Entry *, void *, u32, s32, s32);
s32 fn_8019706C(s32, u32, u32, s32);
void DCInvalidateRange(void *, s32);

s32 fn_801949DC(s32 idx, u32 addr, u32 len)
{
    u32 sz;
    s32 n;

    if (idx < 0 || idx >= 0x10) {
        return -1;
    }
    if ((s32) addr % 32 != 0) {
        return -1;
    }
    if (len == 0) {
        return 0;
    }
    if (lbl_803358E8[idx].f3C == -1) {
        return -1;
    }
    switch (lbl_803358E8[idx].f58) {
    case 0:
    case 1:
    case 4:
        sz = len & 0xFFFFFFE0;
        if (sz == 0) {
            return -1;
        }
        if (lbl_803358E8[(u32) idx].f54 != 1) {
            lbl_803358E8[(u32) idx].f54 = 1;
            n = fn_8013C790(&lbl_803358E8[(u32) idx], (void *) addr, sz,
                            lbl_803358E8[(u32) idx].f48, lbl_803358E8[(u32) idx].f40);
            lbl_803358E8[(u32) idx].f54 = 0;
            if (n >= 0) {
                { u32 c = (u32) n; lbl_803358E8[(u32) idx].f48 += c; DCInvalidateRange((void *) addr, c); }
            }
        } else {
            n = -1;
        }
        return n;
    case 2:
    case 3:
        return fn_8019706C(idx, addr, len, lbl_803358E8[idx].f48);
    default:
        return -1;
    }
}
