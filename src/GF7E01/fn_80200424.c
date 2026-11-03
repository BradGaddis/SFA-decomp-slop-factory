#include "types.h"
#define AT_ADDRESS(addr) : (addr)
volatile unsigned int __EXIRegs[] AT_ADDRESS(0XCC006800);


extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern u32 __OSMaskInterrupts(u32);
extern u32 *lbl_80386C08;
extern u8 lbl_80386C0C;
extern u32 lbl_80386BF8;

void fn_80200424(u32 *arg0, u32 arg1) {
    s32 level;

    level = OSDisableInterrupts();
    lbl_80386C08 = (u32 *) &lbl_80386C0C;
    *arg0 = (u32) lbl_80386C08;
    lbl_80386BF8 = arg1;
    __OSMaskInterrupts(0x18000);
    __EXIRegs[0xa] = 0;
    OSRestoreInterrupts(level);
}