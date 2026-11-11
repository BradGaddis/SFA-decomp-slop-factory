#include "types.h"

typedef struct {
    u8 pad[0x40];
    s32 f40;
    u8 pad2[4];
    s32 f48;
    s32 (*f4c)(s32, s32, s32);
    s32 f50;
    s32 f54;
    s32 f58;
} Entry;

extern Entry lbl_803358E8[];
extern s32 fn_801952E4(s32);
extern s32 fn_8013C8CC(Entry *, s32, s32 (*)(s32), s32);
extern s32 fn_80195018(s32);

s32 fn_80195170(s32 idx, s32 arg1, s32 mode, s32 (*a2)(s32, s32, s32), s32 a3) {
    s32 off = 0;
    Entry *p;
    s32 (*fp)(s32, s32, s32);

    if (idx < 0 || idx >= 0x10) {
        return -1;
    }
    switch (mode) {
    case 0:
        off = arg1;
        break;
    case 1:
        off = arg1 + lbl_803358E8[idx].f48;
        break;
    case 2:
        off = arg1 + fn_801952E4(idx);
        break;
    }
    switch (lbl_803358E8[idx].f58) {
    case 0:
    case 1:
    case 4:
        lbl_803358E8[idx].f4c = a2;
        lbl_803358E8[idx].f50 = a3;
        if (lbl_803358E8[idx].f54 != 1) {
            lbl_803358E8[idx].f54 = 1;
            if (fn_8013C8CC(&lbl_803358E8[idx], off, fn_80195018, lbl_803358E8[idx].f40) != 0) {
                break;
            }
            lbl_803358E8[idx].f54 = -1;
        }
        return -1;
    case 2:
    case 3:
        lbl_803358E8[idx].f4c = a2;
        lbl_803358E8[idx].f50 = a3;
        fp = lbl_803358E8[idx].f4c;
        if (fp != 0) {
            fp(idx, lbl_803358E8[idx].f48, lbl_803358E8[idx].f50);
        }
        break;
    }
    return idx;
}
