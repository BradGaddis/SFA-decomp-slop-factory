#include "types.h"

typedef s64 OSTime;
typedef struct OSContext OSContext;
typedef struct OSAlarm {
    u8 pad[0x30];
} OSAlarm;
typedef void (*CARDCallback)(s32 chan, s32 result);

#define CARD_RESULT_READY 0
#define CARD_RESULT_NOCARD -3
#define EXI_WRITE 1

/* CARDControl subset: only the fields Retry/SetupTimeoutAlarm touch. */
typedef struct CARDControl {
    /* 0x000 */ BOOL attached;
    /* 0x004 */ s32 result;
    /* 0x008 */ u16 size;
    /* 0x00A */ u16 pageSize;
    /* 0x00C */ s32 sectorSize;
    /* 0x010 */ u16 cBlock;
    /* 0x012 */ u16 vendorID;
    /* 0x014 */ s32 latency;
    /* 0x018 */ u8 id[12];
    /* 0x024 */ int mountStep;
    /* 0x028 */ int formatStep;
    u8 pad0[0x080 - 0x2C];
    /* 0x080 */ void* workArea;
    /* 0x084 */ void* currentDir;
    /* 0x088 */ u16* currentFat;
    u8 pad1[0x094 - 0x8C];
    /* 0x094 */ u8 cmd[9];
    u8 pad2[0x0A0 - 0x09D];
    /* 0x0A0 */ s32 cmdlen;
    /* 0x0A4 */ volatile u32 mode;
    u8 pad3[0x0B4 - 0x0A8];
    /* 0x0B4 */ void* buffer;
    u8 pad4[0x0E0 - 0x0B8];
    /* 0x0E0 */ OSAlarm alarm;
} CARDControl;

typedef struct CARDID {
    /* 0x000 */ u8 serial[32];
    /* 0x020 */ u16 deviceID;
    /* 0x022 */ u16 size;
    /* 0x024 */ u16 encode;
    /* 0x026 */ u8 padding[470];
    /* 0x1FC */ u16 checkSum;
    /* 0x1FE */ u16 checkSumInv;
} CARDID;

extern CARDControl lbl_802F9820[2];

#define AT_ADDRESS(addr) : (addr)
u32 __OSBusClock AT_ADDRESS(0x80000000 | 0x00F8);
#define OS_BUS_CLOCK __OSBusClock
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToSeconds(ticks) ((ticks) / (OS_TIMER_CLOCK))
#define OSSecondsToTicks(sec) ((sec) * (OS_TIMER_CLOCK))
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))

extern void OSSetAlarm(OSAlarm* alarm, OSTime tick, void (*handler)(OSAlarm*, OSContext*));
extern void fn_8012E338(OSAlarm* alarm);
extern void fn_8014EE7C(OSAlarm* alarm, OSContext* context);
extern void fn_8014EA04(s32 chan, s32 result);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern void EXIUnlock(s32 chan);
extern BOOL EXIDma(s32 chan, void* buf, s32 len, u32 mode, CARDCallback callback);
extern BOOL fn_801377B0(s32 chan, void* buf, s32 len, u32 mode);

static inline void SetupTimeoutAlarm(CARDControl* card) {
    fn_8012E338(&card->alarm);
    switch (card->cmd[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm, OSMillisecondsToTicks(100), fn_8014EE7C);
        break;
    case 0xF3:
        break;
    case 0xF4:
        if (card->pageSize > 0x80) {
            OSSetAlarm(&card->alarm, OSSecondsToTicks((OSTime)2) * (card->cBlock / 0x40),
                       fn_8014EE7C);
            break;
        }
    case 0xF1:
        OSSetAlarm(&card->alarm, OSSecondsToTicks((OSTime)2) * (card->sectorSize / 0x2000),
                   fn_8014EE7C);
        break;
    }
}

s32 fn_8014EF20(s32 chan) {
    CARDControl* card;

    card = &lbl_802F9820[chan];
    if (!EXISelect(chan, 0, 4)) {
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    SetupTimeoutAlarm(card);

    if (!fn_801377B0(chan, card->cmd, card->cmdlen, EXI_WRITE)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    if (card->cmd[0] == 0x52 &&
        !fn_801377B0(chan, (u8*)card->workArea + sizeof(CARDID), card->latency, EXI_WRITE)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    if (card->mode == 0xffffffff) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_READY;
    }

    if (!EXIDma(chan, card->buffer, (s32)((card->cmd[0] == 0x52) ? 512 : card->pageSize), card->mode,
                fn_8014EA04)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    return CARD_RESULT_READY;
}
