#include "types.h"

extern void fn_80003488(void *, void *, u32);
__declspec(section ".data") extern s32 gTRKBigEndian;

s32 fn_801E94B4(u8 * __restrict arg0, u32 * __restrict arg1, s32 arg2) {
    u8 *self = arg0;
    u32 swapped;
    u32 word;
    s32 ofs;
    s32 err;
    s32 result;
    s32 i;
    u32 avail;
    u32 len;
    u8 *p;

    result = 0;
    i = 0;
    while (result == 0 && i < arg2) {
        *(u32 *)&word = *arg1;
        if (gTRKBigEndian != 0) {
            p = (u8 *)&word;
        } else {
            ((u8 *)&swapped)[0] = ((u8 *)&word)[3];
            ((u8 *)&swapped)[1] = ((u8 *)&word)[2];
            ((u8 *)&swapped)[2] = ((u8 *)&word)[1];
            ((u8 *)&swapped)[3] = ((u8 *)&word)[0];
            p = (u8 *)&swapped;
        }
        ofs = M2C_FIELD(self, s32 *, 0xC);
        len = 4;
        err = 0;
        avail = 0x880 - ofs;
        if (avail < 4) {
            err = 0x301;
            len = avail;
        }
        if (len == 1) {
            self[ofs + 0x10] = *p;
        } else {
            fn_80003488(self + ofs + 0x10, p, len);
        }
        result = err;
        arg1++;
        i++;
        M2C_FIELD(self, s32 *, 0xC) = M2C_FIELD(self, s32 *, 0xC) + len;
        M2C_FIELD(self, s32 *, 8) = M2C_FIELD(self, s32 *, 0xC);
    }
    return result;
}
