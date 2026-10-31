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
extern void fn_801EDA98(u32, u32);
extern void fn_801ED8AC(u32, u32, u32);

u32 TRKTargetAccessARAM(u32 arg0, u32 arg1, u32 *arg2, s32 arg3) {
    Status saved = gTRKExceptionStatus_8029840C;
    u32 r = 0;

    gTRKExceptionStatus_8029840C.b0D = 0;
    if (arg3 != 0) {
        fn_801EDA98(arg0, arg1);
    } else {
        fn_801ED8AC(arg0, arg1, (u32)arg2);
    }
    if (gTRKExceptionStatus_8029840C.b0D != 0) {
        r = 0x702;
        *arg2 = 0;
    }
    gTRKExceptionStatus_8029840C = saved;
    return r;
}
