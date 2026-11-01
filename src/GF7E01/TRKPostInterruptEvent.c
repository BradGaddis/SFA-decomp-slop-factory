#include "types.h"

typedef struct {
    u8 pad0[0x80];
    u32 f80;
    u8 pad84[0x274];
    u32 reg2F8;
} CPUState;

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
} State;

__declspec(section ".data") extern CPUState gTRKCPUState;
__declspec(section ".data") extern State gTRKState;

extern void fn_801ECFB0(void *, u32);
extern void fn_801E8E64(void *, u32);
extern void fn_801E8E7C(void *);

void TRKPostInterruptEvent(void) {
    u32 buf[6];
    u32 evt;

    if (gTRKState.f9C != 0) {
        gTRKState.f9C = 0;
        return;
    }
    switch (gTRKCPUState.reg2F8 & 0xFFFF) {
    case 0xD00:
    case 0x700:
        fn_801ECFB0(&buf[0], gTRKCPUState.f80);
        if (buf[0] == 0x0FE00000) {
            evt = 5;
        } else {
            evt = 3;
        }
        break;
    default:
        evt = 4;
        break;
    }
    fn_801E8E64(&buf[1], evt);
    fn_801E8E7C(&buf[1]);
}
