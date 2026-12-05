#include "types.h"

#define AT_ADDRESS(addr) : (addr)
volatile u32 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);

extern s32 fn_80200828(u8 *buf, u32 len, u32 mode);
extern s32 fn_802005C4(u32 addr, u32 *buf, s32 size);
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern u8 lbl_80385AD8;

typedef struct {
    u8 pad[0x2C];
    u32 cmd4;
    u32 gap0;
    u32 cmd3;
    u32 gap1;
    u32 cmd2;
    u32 cmd1;
    u32 reply;
} Sp;

s32 fn_80200048(u32 addr, u32 len) {
    Sp sp;
    u32 cpr;
    s32 err;
    u32 align;
    u32 dma;
    s32 level;

    level = OSDisableInterrupts();

    do {
        cpr = __EXIRegs[0xA];
        cpr &= 0x405;
        cpr |= 0xC0;
        __EXIRegs[0xA] = cpr;
        sp.cmd1 = 0x40000000;
        err = !fn_80200828((u8 *) &sp.cmd1, 2, 1);
        while (__EXIRegs[0xD] & 1) {
        }
        err |= !fn_80200828((u8 *) &sp.reply, 4, 0);
        while (__EXIRegs[0xD] & 1) {
        }
        cpr = __EXIRegs[0xA];
        __EXIRegs[0xA] = cpr & 0x405;
    } while (sp.reply & 2);

    lbl_80385AD8++;
    if (lbl_80385AD8 & 1) {
        dma = 0x1000;
    } else {
        dma = 0;
    }
    dma |= 0x1C000;
    align = (len + 3) & ~3;
    while (!fn_802005C4(dma, (u32 *) addr, align)) {
    }

    do {
        cpr = __EXIRegs[0xA];
        cpr &= 0x405;
        cpr |= 0xC0;
        __EXIRegs[0xA] = cpr;
        sp.cmd2 = 0x40000000;
        err = !fn_80200828((u8 *) &sp.cmd2, 2, 1);
        while (__EXIRegs[0xD] & 1) {
        }
        err |= !fn_80200828((u8 *) &sp.reply, 4, 0);
        while (__EXIRegs[0xD] & 1) {
        }
        cpr = __EXIRegs[0xA];
        __EXIRegs[0xA] = cpr & 0x405;
    } while (sp.reply & 2);

    dma = ((((lbl_80385AD8 << 16) | 0x1F000000 | len) & 0x1FFFFFFF)) | 0xC0000000;
    do {
        cpr = __EXIRegs[0xA];
        cpr &= 0x405;
        cpr |= 0xC0;
        __EXIRegs[0xA] = cpr;
        sp.cmd3 = dma;
        err = !fn_80200828((u8 *) &sp.cmd3, 4, 1);
        while (__EXIRegs[0xD] & 1) {
        }
        cpr = __EXIRegs[0xA];
        __EXIRegs[0xA] = cpr & 0x405;
    } while (err);

    do {
        cpr = __EXIRegs[0xA];
        cpr &= 0x405;
        cpr |= 0xC0;
        __EXIRegs[0xA] = cpr;
        sp.cmd4 = 0x40000000;
        err = !fn_80200828((u8 *) &sp.cmd4, 2, 1);
        while (__EXIRegs[0xD] & 1) {
        }
        err |= !fn_80200828((u8 *) &sp.reply, 4, 0);
        while (__EXIRegs[0xD] & 1) {
        }
        cpr = __EXIRegs[0xA];
        __EXIRegs[0xA] = cpr & 0x405;
    } while (err || (sp.reply & 2));

    OSRestoreInterrupts(level);
    return 0;
}
