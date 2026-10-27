#include "types.h"

s32 fn_80015AFC(M2C_UNK);                           /* extern */

void fn_80087950(void *arg0) {
    if (fn_80015AFC(0) < 8) {
        M2C_FIELD(arg0, s8 *, 0x61) = 1;
        M2C_FIELD(arg0, s8 *, 0x60) = (s8) (fn_80015AFC(0) >> 4);
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x109) != 0) && (fn_80015AFC(0) < 0x20)) {
        M2C_FIELD(arg0, s8 *, 0x5F) = 1;
        M2C_FIELD(arg0, s8 *, 0x5E) = 1;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x64) <= 0) {
        M2C_FIELD(arg0, s16 *, 0x56) = (s16) (fn_80015AFC(0) - 0x40);
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (fn_80015AFC(0) - 0x80);
        M2C_FIELD(arg0, s16 *, 0x5C) = (s16) (fn_80015AFC(0) - 0x80);
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (fn_80015AFC(0) - 0x80);
        M2C_FIELD(arg0, s32 *, 0x64) = (s32) ((fn_80015AFC(0) << 7) + 0x100);
    }
    M2C_FIELD(arg0, s8 *, 0x10A) = 0;
}
