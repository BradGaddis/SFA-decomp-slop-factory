#include "types.h"

void fn_801AA628(void *, void *, void *, void *);
__declspec(section ".data") extern M2C_UNK lbl_80219DB0;

void fn_801AF1E0(u8 *arg0, u32 arg1, u32 arg2) {
    u8 *base;
    u32 out[2];
    u32 in[2];

    base = (u8 *) &lbl_80219DB0;
    M2C_FIELD(arg0, u32 *, 8) = 1;
    M2C_FIELD(arg0, u32 *, 0xC) = arg1;
    M2C_FIELD(arg0, u32 *, 0x10) = arg2;
    if (M2C_FIELD(arg0, u32 *, 0xC) == 0) {
        M2C_FIELD(arg0, u32 *, 0x18) = 1;
        M2C_FIELD(arg0, u32 *, 0x1C) = 0;
        M2C_FIELD(arg0, u32 *, 0x20) = 0;
        M2C_FIELD(arg0, u32 *, 0x28) = 1;
        M2C_FIELD(arg0, u32 *, 0x2C) = 0;
        M2C_FIELD(arg0, u32 *, 0x30) = 0;
    } else {
        in[0] = M2C_FIELD(arg0, u32 *, 0xC);
        in[1] = M2C_FIELD(arg0, u32 *, 0x10);
        fn_801AA628(in, base + 0x130, base + 0x100, out);
        M2C_FIELD(arg0, u32 *, 0x18) = 1;
        M2C_FIELD(arg0, u32 *, 0x1C) = out[0];
        M2C_FIELD(arg0, u32 *, 0x20) = out[1];
        fn_801AA628(in, base + 0x138, base + 0x100, out);
        M2C_FIELD(arg0, u32 *, 0x28) = 1;
        M2C_FIELD(arg0, u32 *, 0x2C) = out[0];
        M2C_FIELD(arg0, u32 *, 0x30) = out[1];
    }
}
