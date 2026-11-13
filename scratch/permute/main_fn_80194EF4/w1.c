#include "types.h"
__declspec(section ".data") extern u8 lbl_803358E8[];
extern void fn_80194D08();
extern s32 fn_80197260(s32 idx, void *buf, s32 size, s32 field);
#define E(o) (*(s32 *) (lbl_803358E8 + off + (o)))
s32 fn_80194EF4(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 idx; s32 off; s32 ret; s32 *w;
    if ((idx = arg0) < 0 || idx >= 0x10) { return -1; }
    off = idx * 0x5C;
    if (E(0x3C) == -1) { return -1; }
    E(0x4C) = arg3;
    E(0x50) = arg4;
    switch (E(0x58)) {
    case 0: case 1: case 4:
        arg2 &= ~0x1F;
        if (arg2 == 0) { return -1; }
        w = (s32 *) (lbl_803358E8 + off + 0x54);
        if (*w == 1) { return -1; }
        *w = 1;
        ret = DVDReadAsyncPrio((void *) (lbl_803358E8 + off), arg1, arg2, E(0x48), fn_80194D08, E(0x40));
        if (ret == 0) { return -1; }
        return idx;
    case 2: case 3:
        ret = fn_80197260(idx, arg1, arg2, E(0x48));
        if (ret < 0) { return ret; }
        E(0x54) = 1;
        return ret;
    default: return idx;
    }
}
