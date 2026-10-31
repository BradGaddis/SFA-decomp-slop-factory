#define NULL ((void*)0)
#define TRUE 1
#define FALSE 0

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

typedef void (*CARDCallback)(s32 chan, s32 result);

typedef struct DSPTaskInfo DSPTaskInfo;
struct DSPTaskInfo {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16* iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16* dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    void (*init_cb)(void*);
    void (*res_cb)(void*);
    void (*done_cb)(void*);
    void (*req_cb)(void*);
    DSPTaskInfo* next;
    DSPTaskInfo* prev;
    unsigned long long t_context;
    unsigned long long t_task;
};

typedef struct CARDControl CARDControl;
struct CARDControl {
    s32 attached;
    s32 result;
    u16 size;
    u16 pageSize;
    s32 sectorSize;
    u16 cBlock;
    u16 vendorID;
    s32 latency;
    u8 id[12];
    s32 mountStep;
    s32 formatStep;
    u32 scramble;
    DSPTaskInfo task;
    void* workArea;
    void* currentDir;
    u16* currentFat;
    u8 threadQueue[8];
    u8 cmd[12];
    s32 cmdlen;
    volatile u32 mode;
    s32 retry;
    s32 repeat;
    u32 addr;
    void* buffer;
    s32 xferred;
    u16 freeNo;
    u16 startBlock;
    void* fileInfo;
    CARDCallback extCallback;
    CARDCallback txCallback;
    CARDCallback exiCallback;
    CARDCallback apiCallback;
    CARDCallback xferCallback;
    CARDCallback eraseCallback;
    CARDCallback unlockCallback;
    u8 alarm[0x28];
    u32 cid;
    const void* diskID;
};

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    u16 wirelessPadID[4];
    u8 dvdErrorCode;
    u8 _padding0;
    u8 flashIDCheckSum[2];
    u16 gbs;
    u8 _padding1[2];
} OSSramEx;

#define CARD_RESULT_READY 0
#define CARD_RESULT_NOCARD -3
#define CARD_RESULT_WRONGDEVICE -2
#define CARD_RESULT_IOERROR -5
#define CARD_SYSTEM_BLOCK_SIZE 8192
#define CARD_WORKAREA_SIZE (0x10000 - 0x6000)

extern CARDControl lbl_802F9820[2];   /* __CARDBlock */
extern u32 lbl_80269F80[8];           /* SectorSizeTable */
extern u32 lbl_80269FA0[8];           /* LatencyTable */
extern u16 lbl_80385898;              /* __CARDVendorID */

extern s32 EXIGetID(s32 chan, u32 dev, u32* id);
extern s32 fn_80137DC0(s32 chan);        /* EXIProbe */
extern s32 EXIUnlock(s32 chan);
extern void DCInvalidateRange(void* addr, u32 len);
extern OSSramEx* __OSLockSramEx(void);
extern BOOL __OSUnlockSramEx(BOOL flush);

extern s32 fn_8014ECE0(s32 chan, u16* vendorID);   /* __CARDReadVendorID */
extern BOOL fn_8014FCE4(void);                      /* CARDGetFastMode */
extern s32 fn_8014EDD0(s32 chan);                   /* __CARDClearStatus */
extern s32 fn_8014EBF0(s32 chan, u8* status);       /* __CARDReadStatus */
extern s32 fn_80150074(s32 chan, u8* id);           /* __CARDUnlock */
extern s32 fn_8014EB30(s32 chan, BOOL enable);      /* __CARDEnableInterrupt */
extern void __CARDExiHandler(s32 chan, s32 result);      /* __CARDExiHandler */
extern s32 fn_80137BD0(s32 chan, void (*handler)(s32, s32)); /* EXISetExiCallback */
extern s32 __CARDRead(s32 chan, u32 addr, s32 len, void* dst, CARDCallback callback);
extern s32 __CARDPutControlBlock(CARDControl* card, s32 result);       /* __CARDPutControlBlock */
extern void __CARDMountCallback(s32 chan, s32 result);               /* __CARDMountCallback */
extern void DoUnmount(s32 chan, s32 result);               /* DoUnmount */
extern BOOL IsCard(u32 id);                             /* IsCard */

s32 fn_801529DC(s32 chan) {
    CARDControl* card;
    u32 id;
    u8 status;
    s32 result;
    OSSramEx* sram;
    int i;
    u8 checkSum;
    int step;

    card = &lbl_802F9820[chan];
    if (card->mountStep == 0) {
        if (EXIGetID(chan, 0, &id) == 0) {
            result = CARD_RESULT_NOCARD;
        } else if (IsCard(id)) {
            result = CARD_RESULT_READY;
        } else {
            result = CARD_RESULT_WRONGDEVICE;
        }

        if (result < 0)
            goto error;

        card->cid = id;
        card->size = (u16)(id & 0xFC);

        card->sectorSize = lbl_80269F80[(id & 0x00003800) >> 11];

        card->cBlock = (u16)((card->size * 1024 * 1024 / 8) / card->sectorSize);

        card->latency = lbl_80269FA0[(id & 0x00000700) >> 8];

        result = fn_8014ECE0(chan, &card->vendorID);
        if (result < 0)
            goto error;

        if (fn_8014FCE4() && (card->vendorID >> 8) == 0xEC) {
            card->pageSize = 512;
        } else {
            card->pageSize = 128;
        }

        result = fn_8014EDD0(chan);
        if (result < 0)
            goto error;

        result = fn_8014EBF0(chan, &status);
        if (result < 0)
            goto error;

        if (!fn_80137DC0(chan)) {
            result = CARD_RESULT_NOCARD;
            goto error;
        }

        if (!(status & 0x40)) {
            result = fn_80150074(chan, card->id);
            if (result < 0)
                goto error;

            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                sram->flashID[chan][i] = card->id[i];
                checkSum += card->id[i];
            }
            sram->flashIDCheckSum[chan] = (u8)~checkSum;
            __OSUnlockSramEx(TRUE);

            return result;
        } else {
            card->mountStep = 1;

            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++)
                checkSum += sram->flashID[chan][i];

            __OSUnlockSramEx(FALSE);
            if (sram->flashIDCheckSum[chan] != (u8)~checkSum) {
                result = CARD_RESULT_IOERROR;
                goto error;
            }
        }
    }

    if (card->mountStep == 1) {
        if (card->cid == 0x80000004) {
            u16 vendorID;

            sram = __OSLockSramEx();
            vendorID = *(u16*)sram->flashID[chan];
            __OSUnlockSramEx(FALSE);

            if (lbl_80385898 == 0xFFFF || vendorID != lbl_80385898) {
                result = CARD_RESULT_WRONGDEVICE;
                goto error;
            }
        }

        card->mountStep = 2;

        result = fn_8014EB30(chan, TRUE);
        if (result < 0)
            goto error;

        fn_80137BD0(chan, __CARDExiHandler);
        EXIUnlock(chan);
        DCInvalidateRange(card->workArea, CARD_WORKAREA_SIZE);
    }

    step = card->mountStep - 2;
    result = __CARDRead(chan, (u32)card->sectorSize * step, CARD_SYSTEM_BLOCK_SIZE,
                         (u8*)card->workArea + (CARD_SYSTEM_BLOCK_SIZE * step),
                         __CARDMountCallback);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;

error:
    EXIUnlock(chan);
    DoUnmount(chan, result);
    return result;
}
