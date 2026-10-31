#include "types.h"

extern void MWTRACE(u32, const char *, ...);
extern s32 TRKTargetStopped(void);
extern s32 TRKTargetContinue(void);
extern void fn_801EDF88(void *, u32);
extern void memset(void *, s32, u32);
extern u8 lbl_8021C2A4[];

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5[3];
    u8 unk8;
    u8 pad9[0x37];
} DebugPacket;

s32 TRKDoContinue(void) {
    DebugPacket p;
    DebugPacket q;

    MWTRACE(1, (const char *) lbl_8021C2A4);
    if (TRKTargetStopped() == 0) {
        memset(&p, 0, 0x40);
        p.unk4 = 0x80;
        p.unk0 = 0x40;
        p.unk8 = 0x16;
        fn_801EDF88(&p, 0x40);
        return 0;
    }
    memset(&q, 0, 0x40);
    q.unk4 = 0x80;
    q.unk0 = 0x40;
    q.unk8 = 0;
    fn_801EDF88(&q, 0x40);
    return TRKTargetContinue();
}
