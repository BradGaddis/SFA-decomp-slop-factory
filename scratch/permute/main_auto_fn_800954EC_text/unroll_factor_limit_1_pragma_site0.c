#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern s32 lbl_8022F108[];
__declspec(section ".data") extern s32 lbl_802CAF00[];
__declspec(section ".data") extern s32 lbl_802CAF78[];
__declspec(section ".data") extern M2C_UNK lbl_802CD178;
extern char lbl_8020B764[];
extern s32 lbl_80385F44;
extern s32 lbl_80385F4C;
extern s32 lbl_80385F50;
extern s32 lbl_80385F58;
extern s32 lbl_80385F74;
extern s32 lbl_80385F78;
extern s8 lbl_80386148;
extern s32 fn_80095280;

void OSReport(const char *fmt, ...);
s32 fn_800C54D8();
s32 fn_8001A0C8(s32);
s32 fn_800C53EC(s32, s32);
s32 fn_8001A884(s32, s32, s32, s32);

u32 fn_800954EC(s32 arg0, s32 arg1) {
    s32 i;
    s32 n;
    s32 idx;
    s32 size;
    s32 space;
    s32 used;
    u8 *e;

    idx = lbl_80385F74;
    if (idx >= 0x10) {
        return -1;
    }
    if (arg0 < 0 || arg0 >= 0x1E) {
        lbl_80385F44 = 1;
        return -1;
    }
    if (lbl_80385F4C >= 0x1E) {
        lbl_80385F44 = 2;
        return -1;
    }
    n = lbl_80385F4C;
    for (i = 0; i < n; i++) {
        if (lbl_802CAF00[i] == arg0) {
            return 1;
        }
    }
    e = (u8 *)&idx + lbl_802CD178 * 0x10;
    space = lbl_80385F58 - lbl_80385F78;
    if (lbl_80386148 != 0) {
        size = (fn_800C54D8() + 0x1F) & ~0x1F;
    } else {
        size = (fn_8001A0C8(*(s32 *)((u8 *)lbl_8022F108 + arg1 * 0x78 + arg0 * 4)) + 0x1F) & ~0x1F;
    }
    if (size <= 0) {
        return -1;
    }
    if (size >= space) {
        OSReport(lbl_8020B764, size, space);
        lbl_80385F44 = 0x80;
        return -1;
    }
    used = lbl_80385F78;
    *(s32 *)(e + 4) = used;
    *(s32 *)(e + 0) = arg0;
    *(s32 *)(e + 8) = size;
    lbl_80385F74 = idx + 1;
    if (lbl_80386148 != 0) {
        *(s32 *)(e + 0xC) = fn_800C53EC(lbl_80385F50 + used, fn_80095280);
    } else {
        *(s32 *)(e + 0xC) = fn_8001A884(lbl_80385F50 + used,
                                        *(s32 *)((u8 *)lbl_8022F108 + arg1 * 0x78 + arg0 * 4), space, fn_80095280);
    }
    space = lbl_80385F78 + size;
    lbl_80385F78 = space;
    lbl_802CAF00[lbl_80385F4C] = arg0;
    lbl_802CAF78[lbl_80385F4C] = lbl_80385F50 + space;
    lbl_80385F4C += 1;
    return 0;
}
