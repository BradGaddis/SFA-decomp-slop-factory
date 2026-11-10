#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
    u32 w2;
    u8 b0C;
    u8 b0D;
    u8 b0E;
    u8 b0F;
} Status;

__declspec(section ".data") extern Status gTRKExceptionStatus_8029840C;
extern u32 gTRKCPUState[];
extern u32 fn_801E9244(u32 *, u32 *, u32);
extern u32 fn_801E94B4(u32 *, u32 *, u32);

u32 fn_801ECEBC(u32 arg0, u32 arg1, u32 *arg2, u32 *arg3, s32 arg4) {
    Status saved;
    u32 err;
    u32 size;
    u32 *regs;

    if (arg1 > 0x24) {
        return 0x701;
    }
    saved = gTRKExceptionStatus_8029840C;
    gTRKExceptionStatus_8029840C.b0D = 0;
    size = (arg1 - arg0 + 1) * 4;
    *arg3 = size;
    regs = &gTRKCPUState[arg0];
    if (arg4 != 0) {
        err = fn_801E94B4(arg2, regs, arg1 - arg0 + 1);
    } else {
        err = fn_801E9244(arg2, regs, arg1 - arg0 + 1);
    }
    if (gTRKExceptionStatus_8029840C.b0D != 0) {
        err = 0x702;
        *arg3 = 0;
    }
    gTRKExceptionStatus_8029840C = saved;
    return err;
}
