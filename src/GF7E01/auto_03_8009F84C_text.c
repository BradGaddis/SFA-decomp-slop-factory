#include "types.h"

__declspec(section ".sdata2") extern const s8 lbl_80388A80[];

s32 fn_8009F84C(u8 *arg0) {
    const s8 *s;
    s32 off;
    s32 ctrl;
    s32 v;
    s32 t;

    s = lbl_80388A80;
    if ((s8)arg0[0] != *s) {
        return 0;
    }
    if ((s8)arg0[1] != *++s) {
        return 0;
    }
    if ((s8)arg0[2] != *++s) {
        return 0;
    }
    if ((s8)arg0[3] != *++s) {
        return 0;
    }
    off = 0;
    while ((ctrl = *(s32 *)(arg0 + 4)) != 0) {
        if ((u32)(ctrl + 0x10000) == 0xFFFF) {
            v = *(s32 *)(arg0 + 8);
            t = off + v;
            if ((u32)(v + 0x10000) == 0xFFFF) {
                t = off + 1;
            }
            off = t;
            arg0 += 0x20;
        } else {
            arg0 += ctrl;
            off += 1;
        }
    }
    return off;
}

s32 fn_8009F928(u8 *arg0) {
    const s8 *s;
    s32 off;
    s32 idx;
    s32 ctrl;
    s32 v;
    s32 t;

    s = lbl_80388A80;
    if ((s8)arg0[0] != *s) {
        return 0;
    }
    if ((s8)arg0[1] != *++s) {
        return 0;
    }
    if ((s8)arg0[2] != *++s) {
        return 0;
    }
    if ((s8)arg0[3] != *++s) {
        return 0;
    }
    off = 0;
    idx = 0;
    while ((ctrl = *(s32 *)(arg0 + 4)) != 0) {
        if ((u32)(ctrl + 0x10000) == 0xFFFF) {
            v = *(s32 *)(arg0 + 8);
            t = idx + v;
            if ((u32)(v + 0x10000) == 0xFFFF) {
                t = idx + 1;
            }
            idx = t;
            off += 0x20;
            arg0 += 0x20;
        } else {
            off += ctrl;
            arg0 += ctrl;
            idx += 1;
        }
    }
    return off + 0x20;
}
