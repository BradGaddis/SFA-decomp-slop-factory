#include "types.h"

extern void fn_80003488(void *, void *, u32);
__declspec(section ".data") extern s32 gTRKBigEndian;

s32 fn_801E93CC(u8 *arg0, u8 *arg1) {
    u8 buf[8];
    s32 ofs;
    s32 err;
    u32 avail;
    u32 len;
    u8 *p;
    u8 *src;

    if (!(gTRKBigEndian != 0)) {
        return err;
    }
        p = arg1;
        } else {
        p = buf;
        }
        ofs = M2C_FIELD(arg0, s32 *, 0xC);
        len = 8;
        err = 0;
        avail = M2C_FIELD(arg0, s32 *, 8) - ofs;
        if ((s32) avail < (s32) len) {
        err = 0x302;
        len = avail;
        }
        src = arg0 + ofs;
        fn_80003488(p, src + 0x10, len);
        M2C_FIELD(arg0, s32 *, 0xC) = M2C_FIELD(arg0, s32 *, 0xC) + len;
        if ((gTRKBigEndian == 0) && (err == 0)) {
        arg1[0] = p[7];
        arg1[1] = p[6];
        arg1[2] = p[5];
        arg1[3] = p[4];
        arg1[4] = p[3];
        arg1[5] = p[2];
        arg1[6] = p[1];
        arg1[7] = p[0];
}
