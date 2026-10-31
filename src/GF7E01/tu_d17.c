/* Memory card unlock sequence -- the SDK's CARDUnlock.c plus the two DSP
 * callbacks that run the descrambler and BlockReadCallback from CARDRdwr.c.
 *
 *   fn_8014FD00  bitrev()
 *   fn_8014FE6C  ReadArrayUnlock()
 *   fn_8014FFB0  DummyLen()
 *   fn_80150074  __CARDUnlock()
 *   fn_80150BCC  InitCallback()
 *   fn_80150C3C  DoneCallback()
 *   fn_80150F60  BlockReadCallback()
 */

#define NULL ((void*)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

typedef void (*CARDCallback)(s32 chan, s32 result);
typedef void (*DSPCallback)(void* task);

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
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    DSPTaskInfo* next;
    DSPTaskInfo* prev;
    u64 t_context;
    u64 t_task;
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

typedef u8 CARDID[0x200];

typedef struct CARDDecParam {
    u8* inputAddr;
    u32 inputLength;
    u32 aramAddr;
    u8* outputAddr;
} CARDDecParam;

/* Retail split symbols, with the SDK names they belong to. */
extern CARDControl lbl_802F9820[2];   /* __CARDBlock */
extern u8 lbl_80269E20[];             /* CardData */
extern volatile u32 lbl_80385890;     /* next    */

extern s32 EXISelect(s32 chan, u32 dev, u32 freq);
extern void memset(void* dst, int c, u32 n);
extern u32 OSGetTick(void);
extern void DCFlushRange(void* addr, u32 len);
extern void DCInvalidateRange(void* addr, u32 len);
extern DSPTaskInfo* DSPAddTask(DSPTaskInfo* task);               /* DSPAddTask */
extern void DSPSendMailToDSP(u32 mail);                                /* DSPSendMailToDSP */
extern u32 fn_8014DCB8(void);                                     /* DSPCheckMailToDSP */
extern s32 EXIUnlock(s32 chan);
extern s32 EXIDeselect(s32 chan);
extern s32 fn_801377B0(s32 chan, void* buf, s32 len, u32 mode);   /* EXIImmEx */

/* local aliases of the retail split symbols */
extern s32 fn_8014EBF0(s32 chan, void* buf);
extern s32 fn_80137DC0(s32 chan);
extern s32 fn_8014F4F4(s32 chan, void* fn);
extern s32 fn_8014FD00(u32 data);
extern s32 fn_8014FE6C(s32 chan, u32 data, void* rbuf, s32 rlen, int mode);
extern s32 fn_8014FFB0(void);
extern void fn_80150BCC(void* task);
extern void fn_80150C3C(void* task);
extern void fn_80150F60(s32 chan, s32 result);
extern void __CARDMountCallback(s32 chan, s32 result);                    /* __CARDMountCallback */
extern void __CARDPutControlBlock(CARDControl* card, s32 result);

#define OSRoundUp32B(x) (((u32)(x) + 31) & ~31)
#define OS_BASE_CACHED 0x80000000u
#define OSCachedToPhysical(x) ((u32)((u32)(x) - OS_BASE_CACHED))
#define CARD_RESULT_READY 0
#define CARD_RESULT_NOCARD -3
#define CARD_RESULT_IOERROR -5

s32 fn_8014FD00(u32 x)
{
    u32 sign;
    u32 out;
    u32 i;
    u32 lo;
    u32 hi;

    sign = x >> 31;
    lo = 0;
    hi = 1;
    out = 0;
    i = 0;
    for (; i < 32; i++) {
        if (i > 15) {
            if (i == 31) {
                out |= sign;
            } else {
                out |= (x & (1u << i)) >> hi;
                hi += 2;
            }
        } else {
            out |= (x & (1u << i)) << (31 - i - lo);
            lo++;
        }
    }
    return out;
}

s32 fn_8014FE6C(s32 chan, u32 addr, void* buf, s32 len, s32 flag)
{
    CARDControl* c = &lbl_802F9820[chan];
    u8 cmd[5];
    s32 err;

    if (!EXISelect(chan, 0, 4)) {
        return -3;
    }
    addr &= ~0xfffu;
    memset(cmd, 0, 5);
    cmd[0] = 0x52;
    if (flag == 0) {
        cmd[1] = (addr >> 29) & 3;
        cmd[2] = (addr >> 21) & 0xff;
        cmd[3] = (addr >> 19) & 3;
        cmd[4] = (addr >> 12) & 0x7f;
    } else {
        cmd[1] = addr >> 24;
        cmd[2] = (addr >> 16) & 0xff;
    }
    err = !fn_801377B0(chan, cmd, 5, 1);
    err |= !fn_801377B0(chan, (u8*)c->workArea + sizeof(CARDID), c->latency, 1);
    err |= !fn_801377B0(chan, buf, len, 0);
    err |= !EXIDeselect(chan);
    if (err != 0) {
        return -3;
    }
    return 0;
}

static inline u32 CARDRand(void)
{
    lbl_80385890 = lbl_80385890 * 0x41C64E6D + 0x3039;
    return (lbl_80385890 >> 16) & 0x7fff;
}

s32 fn_8014FFB0(void)
{
    u32 sh;
    u32 n;
    s32 v;
    u32 t;
    u8 pad[8];

    n = 0;
    sh = 1;
    lbl_80385890 = OSGetTick();
    v = (CARDRand() & 0x1f) + 1;
    while (v < 4 && n < 10) {
        t = OSGetTick() << sh;
        sh++;
        if (sh > 16) {
            sh = 1;
        }
        lbl_80385890 = t;
        n++;
        v = (CARDRand() & 0x1f) + 1;
    }
    if (v < 4) {
        v = 4;
    }
    return v;
}

static inline u32 exnor_1st(u32 data, u32 rshift)
{
    u32 wk;
    u32 work;
    u32 i;

    work = data;
    for (i = 0; i < rshift; i++) {
        wk = ~(work ^ (work >> 7) ^ (work >> 15) ^ (work >> 23));
        work = (work >> 1) | ((wk << 30) & 0x40000000);
    }
    return work;
}

static inline u32 exnor(u32 data, u32 lshift)
{
    u32 wk;
    u32 work;
    u32 i;

    work = data;
    for (i = 0; i < lshift; i++) {
        wk = ~(work ^ (work << 7) ^ (work << 15) ^ (work << 23));
        work = (work << 1) | ((wk >> 30) & 0x00000002);
    }
    return work;
}

static inline u32 GetInitVal(void)
{
    u32 tmp;
    u32 tick;

    tick = OSGetTick();
    lbl_80385890 = tick;
    tmp = 0x7fec8000;
    tmp |= CARDRand();
    tmp &= 0xfffff000;
    return tmp;
}

s32 fn_80150074(s32 chan, u8* flashID)
{
    u32 init_val;
    u32 data;
    s32 dummy;
    s32 rlen;
    u32 rshift;
    u8 fsts;
    u32 wk, wk1;
    u32 Ans1 = 0;
    u32 Ans2 = 0;
    u32* dp;
    u8 rbuf[64];
    u32 para1A = 0;
    u32 para1B = 0;
    u32 para2A = 0;
    u32 para2B = 0;
    CARDControl* card;
    DSPTaskInfo* task;
    CARDDecParam* param;
    u8* input;
    u8* output;
    u8 pad[0xc];

    card = &lbl_802F9820[chan];
    task = &card->task;
    param = (CARDDecParam*)card->workArea;
    input = (u8*)((u8*)param + sizeof(CARDDecParam));
    input = (u8*)OSRoundUp32B(input);
    output = input + 32;

    fsts = 0;
    init_val = GetInitVal();

    dummy = fn_8014FFB0();
    rlen = dummy;
    if (fn_8014FE6C(chan, init_val, rbuf, rlen, 0) < 0) {
        return CARD_RESULT_NOCARD;
    }

    rshift = (u32)(dummy * 8 + 1);
    wk = exnor_1st(init_val, rshift);
    wk1 = ~(wk ^ (wk >> 7) ^ (wk >> 15) ^ (wk >> 23));
    card->scramble = (wk | ((wk1 << 31) & 0x80000000));
    card->scramble = fn_8014FD00(card->scramble);
    dummy = fn_8014FFB0();
    rlen = 20 + dummy;
    data = 0;
    if (fn_8014FE6C(chan, data, rbuf, rlen, 1) < 0) {
        return CARD_RESULT_NOCARD;
    }

    dp = (u32*)rbuf;
    para1A = *dp++;
    para1B = *dp++;
    Ans1 = *dp++;
    para2A = *dp++;
    para2B = *dp++;
    para1A = (para1A ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    para1B = (para1B ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    Ans1 ^= card->scramble;
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    para2A = (para2A ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    para2B = (para2B ^ card->scramble);
    rshift = (u32)(dummy * 8);
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    rshift = 32 + 1;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    *(u32*)&input[0] = para2A;
    *(u32*)&input[4] = para2B;

    param->inputAddr = input;
    param->inputLength = 8;
    param->outputAddr = output;
    param->aramAddr = 0;

    DCFlushRange(input, 8);
    DCInvalidateRange(output, 4);
    DCFlushRange(param, sizeof(CARDDecParam));

    task->priority = 255;
    task->iram_mmem_addr = (u16*)OSCachedToPhysical(lbl_80269E20);
    task->iram_length = 0x160;
    task->iram_addr = 0;
    task->dsp_init_vector = 0x10;
    task->init_cb = fn_80150BCC;
    task->res_cb = NULL;
    task->done_cb = fn_80150C3C;
    task->req_cb = NULL;
    DSPAddTask(task);

    dp = (u32*)flashID;
    *dp++ = para1A;
    *dp++ = para1B;
    *dp = Ans1;

    return CARD_RESULT_READY;
}

void fn_80150BCC(void* _task)
{
    s32 chan;
    CARDControl* card;
    DSPTaskInfo* task;
    CARDDecParam* param;

    task = _task;
    for (chan = 0; chan < 2; ++chan) {
        card = &lbl_802F9820[chan];
        if ((DSPTaskInfo*)&card->task == task) {
            break;
        }
    }

    param = (CARDDecParam*)card->workArea;

    DSPSendMailToDSP(0xff000000);
    while (fn_8014DCB8()) {
        ;
    }

    DSPSendMailToDSP((u32)param);
    while (fn_8014DCB8()) {
        ;
    }
}

void fn_80150C3C(void* _task)
{
    u8 rbuf[64];
    u32 data;
    s32 dummy;
    s32 rlen;
    u32 rshift;

    u8 unk;
    u32 wk, wk1;
    u32 Ans2;

    s32 chan;
    CARDControl* card;
    s32 result;
    DSPTaskInfo* task;
    CARDDecParam* param;

    u8* input;
    u8* output;

    task = _task;
    for (chan = 0; chan < 2; ++chan) {
        card = &lbl_802F9820[chan];
        if ((DSPTaskInfo*)&card->task == task) {
            break;
        }
    }

    param = (CARDDecParam*)card->workArea;
    input = (u8*)((u8*)param + sizeof(CARDDecParam));
    input = (u8*)OSRoundUp32B(input);
    output = input + 32;

    Ans2 = *(u32*)output;
    dummy = fn_8014FFB0();
    rlen = dummy;
    data = ((Ans2 ^ card->scramble) & 0xffff0000);
    if (fn_8014FE6C(chan, data, rbuf, rlen, 1) < 0) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }

    rshift = (u32)((dummy + 4 + card->latency) * 8 + 1);
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    dummy = fn_8014FFB0();
    rlen = dummy;
    data = (((Ans2 << 16) ^ card->scramble) & 0xffff0000);
    if (fn_8014FE6C(chan, data, rbuf, rlen, 1) < 0) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }

    result = fn_8014EBF0(chan, &unk);
    if (!fn_80137DC0(chan)) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }

    if (result == CARD_RESULT_READY && !(unk & 0x40)) {
        EXIUnlock(chan);
        result = CARD_RESULT_IOERROR;
    }

    __CARDMountCallback(chan, result);
}

void fn_80150F60(s32 chan, s32 result)
{
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_802F9820[chan];

    if ((result >= 0)) {
        card->xferred += 0x200;
        card->addr += 0x200;
        ((u8*)card->buffer) += 0x200;

        if (--card->repeat > 0) {
            result = fn_8014F4F4(chan, (void*)fn_80150F60);
            if (result >= 0) {
                return;
            }
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }

    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = NULL;
        callback(chan, result);
    }
}


