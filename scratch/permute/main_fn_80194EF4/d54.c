#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern void fn_80194D08();
extern s32 fn_80197260(s32 idx, void *buf, s32 size, s32 field);
typedef struct Entry { u8 pad0[0x3C]; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; s32 f54; s32 f58; } Entry;
s32 fn_80194EF4(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    Entry *e; s32 idx; s32 off; s32 ret; s32 *w;
    if ((idx = arg0) < 0 || idx >= 0x10) { return -1; }
    off = idx * 0x5C;
    e = (Entry *) ((u8 *) &lbl_803358E8 + off);
    if (e->f3C == -1) { return -1; }
    e->f4C = arg3;
    e->f50 = arg4;
    switch (e->f58) {
    case 0: case 1: case 4:
        arg2 &= ~0x1F;
        if (arg2 == 0) { return -1; }
        if (*(s32 *) ((u8 *) e + 0x54) == 1) { return -1; }
        *(s32 *) ((u8 *) e + 0x54) = 1;
        ret = DVDReadAsyncPrio((void *)e, arg1, arg2, *(s32 *) ((u8 *) e + 0x48), fn_80194D08, *(s32 *) ((u8 *) e + 0x40));
        if (ret == 0) { return -1; }
        return idx;
    case 2: case 3:
        ret = fn_80197260(idx, arg1, arg2, e->f48);
        if (ret < 0) { return ret; }
        e->f54 = 1;
        return ret;
    default: return idx;
    }
}
