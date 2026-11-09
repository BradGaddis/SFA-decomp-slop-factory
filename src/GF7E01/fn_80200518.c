#include "types.h"

#define AT_ADDRESS(addr) : (addr)
volatile u32 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);

extern s32 fn_80200828(u8* buf, u32 len, u32 mode);

int fn_80200518(u32* arg0) {
    u32 err;
    u32 cmd[4];
    u32 cpr;

    cpr = __EXIRegs[0xA];
    cpr &= 0x405;
    cpr |= 0xC0;
    __EXIRegs[0xA] = cpr;

    cmd[3] = 0x40000000;
    err = !fn_80200828((u8*)cmd + 0xC, 2, 1);
    while (__EXIRegs[0xD] & 1) {
    }
    err |= !fn_80200828((u8*)arg0, 4, 0);
    while (__EXIRegs[0xD] & 1) {
    }

    cpr = __EXIRegs[0xA];
    __EXIRegs[0xA] = cpr & 0x405;

    return !err;
}
