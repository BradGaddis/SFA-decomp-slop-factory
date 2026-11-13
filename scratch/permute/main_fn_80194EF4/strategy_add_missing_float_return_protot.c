#include "types.h"
__declspec(section ".data") extern u8 lbl_803358E8[];
extern void fn_80194D08();
extern s32 fn_80197260(s32 idx, void *buf, s32 size, s32 field);
s32 fn_80194EF4(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 idx; s32 off; s32 ret;
    if ((idx = arg0) < 0 || idx >= 0x10) { return -1; }
    off = idx * 0x5C;
    if (*(s32 *) (lbl_803358E8 + off + 60) == -1) { return -1; }
    *(s32 *) (lbl_803358E8 + off + 76) = arg3;
    *(s32 *) (lbl_803358E8 + off + 80) = arg4;
    switch (*(s32 *) (lbl_803358E8 + off + 88)) {
    case 0: case 1: case 4:
        arg2 &= ~0x1F;
        if (arg2 == 0) { return -1; }
        if (*(s32 *) (lbl_803358E8 + off + 84) == 1) { goto fail; }
        *(s32 *) (lbl_803358E8 + off + 84) = 1;
        ret = DVDReadAsyncPrio((void *) ((u8 *) lbl_803358E8 + off), arg1, arg2, *(s32 *) (lbl_803358E8 + off + 72), fn_80194D08, *(s32 *) (lbl_803358E8 + off + 64));
        if (!ret) { return -1; }
        return idx;
    fail: return -1;
    case 2: case 3:
        /* add `extern f32 fn_80197260(s32);` at file scope if retail shows a bare `bl` with no conversion */
        /* add `extern f32 fn_80197260(s32);` at file scope if retail shows a bare `bl` with no conversion */
        ret = fn_80197260(idx, arg1, arg2, *(s32 *) (lbl_803358E8 + off + 72));
        if (ret < 0) { return ret; }
        *(s32 *) (lbl_803358E8 + off + 84) = 1;
        return ret;
    default: return idx;
    }
}
