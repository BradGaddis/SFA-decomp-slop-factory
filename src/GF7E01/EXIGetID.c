#include "types.h"

#define STATE_ATTACHED 8

typedef void (*EXICallback)(s32 chan, void* context);

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    int immLen;
    u8* immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    int items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_802DE2F0[3];
extern u32 IDSerialPort1_80386558;
s32 __gUnknown800030C0[3] : (0x800030C0);

extern int __EXIProbe_80137C4C(s32 chan);
extern void SetExiInterruptMask_80137460(s32 chan, EXIControl* exi);
extern void UnlockedHandler_80138A64(s32 chan, void* context);
extern u32 EXIClearInterrupts(s32 chan, int exi, int tc, int ext);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern u32 __OSMaskInterrupts(u32 mask);
extern int EXILock(s32 chan, u32 dev, EXICallback callback);
extern int EXISelect(s32 chan, u32 dev, u32 freq);
extern int EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
extern int EXISync(s32 chan);
extern int EXIDeselect(s32 chan);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern void* memmove(void* dst, const void* src, u32 n);

static inline int __EXIAttach(s32 chan, EXICallback extCallback) {
    EXIControl* exi;
    BOOL enabled;

    exi = &Ecb_802DE2F0[chan];
    enabled = OSDisableInterrupts();

    if ((exi->state & STATE_ATTACHED) || !__EXIProbe_80137C4C(chan)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    EXIClearInterrupts(chan, 1, 0, 0);
    exi->extCallback = extCallback;
    __OSUnmaskInterrupts(0x100000U >> (chan * 3));
    exi->state |= STATE_ATTACHED;

    OSRestoreInterrupts(enabled);
    return 1;
}

static inline int __EXIDetach(s32 chan) {
    EXIControl* exi;
    BOOL enabled;

    exi = &Ecb_802DE2F0[chan];
    enabled = OSDisableInterrupts();

    if (!(exi->state & STATE_ATTACHED)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }

    if ((exi->state & 16) && (exi->dev == 0)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~STATE_ATTACHED;
    __OSMaskInterrupts(0x500000U >> (chan * 3));

    OSRestoreInterrupts(enabled);
    return 1;
}

static inline int __EXIUnlock(s32 chan) {
    EXIControl* exi;
    BOOL enabled;
    EXICallback unlockedCallback;

    exi = &Ecb_802DE2F0[chan];
    enabled = OSDisableInterrupts();

    if (!(exi->state & 16)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~16;
    SetExiInterruptMask_80137460(chan, exi);
    if (exi->items > 0) {
        unlockedCallback = exi->queue[0].callback;
        if (--exi->items > 0) {
            memmove(&exi->queue[0], &exi->queue[1], exi->items * 8);
        }
        unlockedCallback(chan, 0);
    }

    OSRestoreInterrupts(enabled);
    return 1;
}

s32 EXIGetID(s32 chan, u32 dev, u32* id) {
    EXIControl* exi = &Ecb_802DE2F0[chan];
    int err;
    u32 cmd;
    s32 startTime;
    BOOL enabled;

    if (chan == 0 && dev == 2 && IDSerialPort1_80386558 != 0) {
        *id = IDSerialPort1_80386558;
        return 1;
    }

    if ((chan < 2) && (dev == 0)) {
        if ((__EXIProbe_80137C4C(chan) == 0)) {
            return 0;
        }

        if (exi->idTime == __gUnknown800030C0[chan]) {
            *id = exi->id;
            return exi->idTime;
        }

        if (!__EXIAttach(chan, 0)) {
            return 0;
        }

        startTime = __gUnknown800030C0[chan];
    }

    enabled = OSDisableInterrupts();

    err = !EXILock(chan, dev, (chan < 2 && dev == 0) ? UnlockedHandler_80138A64 : 0);
    if (err == 0) {
        err = !EXISelect(chan, dev, 0);
        if (err == 0) {
            cmd = 0;
            err |= !EXIImm(chan, &cmd, 2, 1, 0);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, id, 4, 0, 0);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }

        __EXIUnlock(chan);
    }

    OSRestoreInterrupts(enabled);

    if ((chan < 2) && (dev == 0)) {
        __EXIDetach(chan);
        enabled = OSDisableInterrupts();
        err |= __gUnknown800030C0[chan] != startTime;

        if (!err) {
            exi->id = *id;
            exi->idTime = startTime;
        }

        OSRestoreInterrupts(enabled);

        if (err) {
            return 0;
        }

        return exi->idTime;
    }

    if (err) {
        return 0;
    }

    return 1;
}
