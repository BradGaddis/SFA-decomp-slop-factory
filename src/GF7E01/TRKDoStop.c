#include "types.h"

extern s32 TRKTargetStop(void);
extern void fn_801EDF88(void *, u32);
extern void memset(void *, s32, u32);

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5[3];
    u8 unk8;
    u8 pad9[0x37];
} Packet;

s32 TRKDoStop(void) {
    Packet p;
    s32 r;

    switch (TRKTargetStop()) {
    case 0x0:
        r = 0;
        break;
    case 0x704:
        r = 0x21;
        break;
    case 0x705:
        r = 0x22;
        break;
    case 0x706:
        r = 0x20;
        break;
    default:
        r = 1;
        break;
    }
    memset(&p, 0, 0x40);
    p.unk4 = 0x80;
    p.unk0 = 0x40;
    p.unk8 = r;
    fn_801EDF88(&p, 0x40);
    return 0;
}
