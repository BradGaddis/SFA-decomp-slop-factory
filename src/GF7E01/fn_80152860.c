#include "types.h"

typedef struct {
    s32 attached;
    u32 unk4;
    u16 size;
    u16 unkA;
    u32 sectorSize;
    u8 pad0x10[0x14];
    s32 mountStep;
    u8 pad0x28[0xE8];
} CARDControl;

extern CARDControl lbl_802F9820[];
extern u32 lbl_80269F80[];
extern s32 fn_80137E40(s32);
extern u32 fn_80138A4C(s32);
extern s32 fn_80152794(u32);
extern BOOL EXIGetID(s32, s32, u32 *);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL);

s32 fn_80152860(s32 chan, s32 *memSize, s32 *sectorSize)
{
    u32 id;
    CARDControl *card;
    BOOL enabled;
    s32 result;
    int probe;

    if (chan < 0 || 2 <= chan)
        return -0x80;

    if (*(u8 *)0x800030E3 & 0x80) {
        return -3;
    }

    card = &lbl_802F9820[chan];
    enabled = OSDisableInterrupts();

    probe = fn_80137E40(chan);
    if (probe == -1)
        result = -3;
    else if (probe == 0)
        result = -1;
    else if (card->attached) {
        if (card->mountStep < 1)
            result = -1;
        else {
            if (memSize)
                *memSize = card->size;

            if (sectorSize)
                *sectorSize = card->sectorSize;

            result = 0;
        }
    } else if (fn_80138A4C(chan) & 8)
        result = -2;
    else if (!EXIGetID(chan, 0, &id))
        result = -1;
    else if (fn_80152794(id)) {
        if (memSize)
            *memSize = (s32)(id & 0xfc);

        if (sectorSize)
            *sectorSize = lbl_80269F80[(id & 0x3800) >> 11];
        result = 0;
    } else {
        result = -2;
    }

    OSRestoreInterrupts(enabled);
    return result;
}
