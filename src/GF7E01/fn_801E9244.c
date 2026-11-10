#include "types.h"

extern void fn_80003488(void *, void *, u32);
__declspec(section ".data") extern s32 gTRKBigEndian;

s32 fn_801E9244(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 buf[4];
    s32 ofs;
    s32 err;
    u32 avail;
    u32 len;
    u8 *p;
    u8 *dst;
    s32 i;
    s32 e;

    dst = arg1;
    err = 0;
    i = 0;
    while (err == 0 && i < arg2) {
        if (gTRKBigEndian != 0) {
            p = dst;
        } else {
            p = buf;
        }
        ofs = M2C_FIELD(arg0, s32 *, 0xC);
        len = 4;
        e = 0;
        avail = M2C_FIELD(arg0, s32 *, 8) - ofs;
        if (len > avail) {
            e = 0x302;
            len = avail;
        }
        fn_80003488(p, (u8 *) arg0 + ofs + 0x10, len);
        M2C_FIELD(arg0, s32 *, 0xC) = M2C_FIELD(arg0, s32 *, 0xC) + len;
        if (gTRKBigEndian == 0 && e == 0) {
            dst[0] = p[3];
            dst[1] = p[2];
            dst[2] = p[1];
            dst[3] = p[0];
        }
        err = e;
        dst += 4;
        i += 1;
    }
    return err;
}
