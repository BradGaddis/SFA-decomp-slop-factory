#include "types.h"

#define AT_ADDRESS(addr) : (addr)
volatile u32 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);

extern s32 fn_80200828(u8* buf, u32 len, u32 mode);

int fn_802005C4(u32 addr, u32* __restrict buf, s32 size) {
    u32 *self = buf;
    u32 err;
    u32 cmd[5];
    u32 cpr;

    cpr = __EXIRegs[0xA];
    cpr &= 0x405;
    cpr |= 0xC0;
    __EXIRegs[0xA] = cpr;

    cmd[4] = ((addr << 8) & 0x01FFFC00) | 0xA0000000;
    err = !fn_80200828((u8*)&cmd[4], 4, 1);
    while (__EXIRegs[0xD] & 1) {
    }
    while (size) {
        cmd[3] = *self;
        self++;
        err |= !fn_80200828((u8*)&cmd[3], 4, 1);
        while (__EXIRegs[0xD] & 1) {
        }
        size -= 4;
        if (size < 0) {
            size = 0;
        }
    }

    cpr = __EXIRegs[0xA];
    __EXIRegs[0xA] = cpr & 0x405;

    return !err;
}
