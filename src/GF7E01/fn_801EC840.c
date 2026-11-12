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
extern u8 gTRKRestoreFlags[12];
extern u32 gTRKCPUState[];
extern u32 fn_801E9244(u32 *, u32 *, u32);
extern u32 fn_801E94B4(u32 *, u32 *, u32);

u32 fn_801EC840(u32 arg0, u32 arg1, u32 *arg2, u32 *arg3, s32 arg4) {
    Status saved;
    u32 err;
    u32 n;
    u32 *regs;
    u8 *base;
    if (arg1 > 0x60) {
        return 0x701;
    }
    saved = gTRKExceptionStatus_8029840C;
    gTRKExceptionStatus_8029840C.b0D = 0;
    *arg3 = 0;
    if (arg0 > arg1) {
        goto done;
    }
    n = arg1 - arg0 + 1;
    base = (u8 *)gTRKCPUState;
    *arg3 += n * 4;
    regs = (u32 *)((u8 *)&gTRKCPUState[arg0] + 0x1A8);
    if (arg4 != 0) {
        err = fn_801E94B4(arg2, regs, n);
        goto done;
    }
    if ((u8 *)regs <= base + 0x1EC) {
        if ((u8 *)regs + n * 4 - 4 >= base + 0x1E8) {
            gTRKRestoreFlags[0] = 1;
        }
    }
    if ((u8 *)regs <= (u8 *)gTRKCPUState + 0x278) {
        if ((u8 *)regs + n * 4 - 4 >= (u8 *)gTRKCPUState + 0x278) {
            gTRKRestoreFlags[1] = 1;
        }
    }
    err = fn_801E9244(arg2, regs, n);
done:
    if (gTRKExceptionStatus_8029840C.b0D != 0) {
        err = 0x702;
        *arg3 = 0;
    }
    gTRKExceptionStatus_8029840C = saved;
    return err;
}
