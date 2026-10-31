#include "types.h"

void fn_80003488(void *, void *, u32);
__declspec(section ".data") extern s32 gTRKBigEndian;

s32 TRKAppendBuffer1_ui64(u8 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 buf2[8];
    u8 buf[8];
    u8 *p;
    u32 len;
    s32 err;
    u32 max;
    u32 i;

    *(u32 *) buf = arg2;
    *(u32 *) (buf + 4) = arg3;
    if (gTRKBigEndian != 0) {
        p = buf;
    } else {
        for (i = 0; i < 8; i++) {
            buf2[i] = buf[7 - i];
        }
        p = buf2;
    }
    len = M2C_FIELD(arg0, u32 *, 0xC);
    max = 8;
    err = 0;
    if (0x880 - len < 8) {
        err = 0x301;
        max = 0x880 - len;
    }
    if (max == 1) {
        arg0[len + 0x10] = *p;
    } else {
        fn_80003488(arg0 + len + 0x10, p, max);
    }
    M2C_FIELD(arg0, u32 *, 0xC) = M2C_FIELD(arg0, u32 *, 0xC) + max;
    M2C_FIELD(arg0, u32 *, 8) = M2C_FIELD(arg0, u32 *, 0xC);
    return err;
}
