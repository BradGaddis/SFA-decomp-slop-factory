#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } TRKEventQueue;

extern void MWTRACE(u32, ...);
extern TRKEventQueue lbl_803839C0;
extern const char lbl_8021C0A0[];

u32 TRKInitializeSerialHandler(void) {
    const char* msg = lbl_8021C0A0;
    u32 b0;
    lbl_803839C0.f0 = -1;
    lbl_803839C0.f8 = 0;
    lbl_803839C0.fC = 0;
    MWTRACE(1, msg, 0x40);
    MWTRACE(1, msg + 0x24, 0x40);
    MWTRACE(1, msg + 0x48, 0x40);
    MWTRACE(1, msg + 0x6C, 0x40);
    MWTRACE(1, msg + 0x8C, 0x40);
    MWTRACE(1, msg + 0xAC, 0x40);
    return 0;
}
