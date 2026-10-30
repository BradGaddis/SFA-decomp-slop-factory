/* GXMisc.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x80157A6C-0x80158358 (2284 bytes)
 * covers these retail split units, in order:
 *   0x80157A6C  GXSetMisc
 *   0x80157B00  fn_80157B00
 *   0x80157B5C  fn_80157B5C
 *   0x80157CC8  fn_80157CC8
 *   0x80157E90  fn_80157E90
 *   0x80157F44  fn_80157F44
 *   0x80157FC4  fn_80157FC4
 *   0x80157FE8  fn_80157FE8
 *   0x80157FFC  fn_80157FFC
 *   0x8015801C  fn_8015801C
 *   0x80158034  fn_80158034
 *   0x80158098  fn_80158098
 *   0x801580B0  fn_801580B0
 *   0x801580D4  fn_801580D4
 *   0x801580EC  fn_801580EC
 *   0x8015810C  fn_8015810C
 *   0x80158130  fn_80158130
 *   0x80158154  fn_80158154
 *   0x80158198  fn_80158198
 *   0x80158220  fn_80158220
 *   0x80158264  fn_80158264
 *   0x801582E4  __GXPEInit
 */
#define GXGetGPFifo fn_80156D6C
#define OSSleepThread fn_80136C44
#define OSWakeupThread fn_80136D30
#define PPCSync fn_8012D470
#define __GXCleanGPFifo fn_80156C64
#define __GXSetDirtyState fn_80158358

#include <stddef.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

GXDrawSyncCallback fn_80158154(GXDrawSyncCallback cb);
void fn_801580D4(GXBool dither);
 void fn_80158198(__OSInterrupt interrupt, OSContext* context);
void __GXPEInit(void);
void fn_80158098(GXBool update_enable);
void GXSetMisc(GXMiscToken token, u32 val);
static inline void __gxtu___GXAbortWait(u32 clocks);
void fn_80157CC8(void);
void fn_801580B0(GXBool enable, u8 alpha);
GXDrawDoneCallback fn_80158220(GXDrawDoneCallback cb);
void fn_80157FC4(void);
void fn_80158130(u16 x, u16 y, u32* z);
void fn_80157F44(void);
void fn_801580EC(GXBool compare_enable, GXCompare func, GXBool update_enable);
 void fn_80158264(__OSInterrupt interrupt, OSContext* context);
void fn_80157B5C(void);
void fn_8015801C(GXBool update_enable);
void fn_8015810C(u16 x, u16 y, u32* color);
static inline void __gxtu_GXWaitDrawDone(void);
static inline void __gxtu___GXAbortWaitPECopyDone(void);
void fn_80157FFC(GXAlphaReadMode mode);
void fn_80157FE8(GXCompare func, u8 threshold);
void fn_80158034(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op);
static inline void __gxtu_GXSetDrawDone(void);
void fn_80157B00(void);
void fn_80157E90(u16 token);
extern GXFifoObj* fn_80156D6C(void);


extern GXDrawSyncCallback lbl_803868D8;
extern GXDrawDoneCallback lbl_803868DC;
extern u8 lbl_803868E0;
extern OSThreadQueue lbl_803868E4;

#define TokenCB lbl_803868D8
#define DrawDoneCB lbl_803868DC
#define DrawDone lbl_803868E0
#define FinishQueue lbl_803868E4

void GXSetMisc(GXMiscToken token, u32 val) {
    switch (token) {
    case GX_MT_XF_FLUSH:
        __GXData->vNum = val;
        __GXData->vNumNot = !__GXData->vNum;
        __GXData->bpSentNot = 1;

        if (__GXData->vNum != 0) {
            __GXData->dirtyState |= 8;
        }
        break;
    case GX_MT_DL_SAVE_CONTEXT:
        ASSERTMSGLINE(223, !__GXData->inDispList, "GXSetMisc: Cannot change DL context setting while making a display list");
        __GXData->dlSaveContext = (val != 0);
        break;
    case GX_MT_ABORT_WAIT_COPYOUT:
        __GXData->abtWaitPECopy = (val != 0);
        break;
    case GX_MT_NULL:
        break;
    default:
#if DEBUG
        OSReport("GXSetMisc: bad token %d (val %d)\n", token, val);
#endif
        break;
    }
}

void fn_80157B00(void) {
    CHECK_GXBEGIN(270, "fn_80157B00");
    if (__GXData->dirtyState) {
        __GXSetDirtyState();
    }
    
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);

    PPCSync();
}



static inline void __gxtu___GXAbortWait(u32 clocks) {
    OSTime time0;
    OSTime time1;

    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while (time1 - time0 <= (clocks / 4));
}

static inline void __gxtu___GXAbortWaitPECopyDone(void) {
    u32 peCnt0;
    u32 peCnt1;

    peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    do {
        peCnt1 = peCnt0;
        __gxtu___GXAbortWait(32);

        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    } while (peCnt0 != peCnt1);
}

void fn_80157B5C(void) {
    if (__GXData->abtWaitPECopy && GXGetGPFifo() != (GXFifoObj*)NULL) {
        __gxtu___GXAbortWaitPECopyDone();
    }

    __PIRegs[0x18 / 4] = 1;
    __gxtu___GXAbortWait(200);
    __PIRegs[0x18 / 4] = 0;
    __gxtu___GXAbortWait(20);
}

void fn_80157CC8(void) {
    fn_80157B5C();

    if (GXGetGPFifo() != (GXFifoObj*)NULL) {
        __GXCleanGPFifo();
        __GXInitRevisionBits();
        __GXData->dirtyState = 0;
        fn_80157B00();
    }
}

void fn_80157E90(u16 token) {
    BOOL enabled;
    u32 reg;

    CHECK_GXBEGIN(430, "fn_80157E90");

    enabled = OSDisableInterrupts();
    reg = token | 0x48000000;
    GX_WRITE_RAS_REG(reg);
    SET_REG_FIELD(443, reg, 16, 0, token);
    SET_REG_FIELD(443, reg, 8, 24, 0x47);
    GX_WRITE_RAS_REG(reg);
    fn_80157B00();
    OSRestoreInterrupts(enabled);
    __GXData->bpSentNot = 0;
}



static inline void __gxtu_GXSetDrawDone(void) {
    u32 reg;
    BOOL enabled;

    CHECK_GXBEGIN(488, "__gxtu_GXSetDrawDone");
    enabled = OSDisableInterrupts();
    reg = 0x45000002;
    GX_WRITE_RAS_REG(reg);
    fn_80157B00();
    DrawDone = 0;
    OSRestoreInterrupts(enabled);
}

static inline void __gxtu_GXWaitDrawDone(void) {
    BOOL enabled;

    CHECK_GXBEGIN(534, "__gxtu_GXWaitDrawDone");

    enabled = OSDisableInterrupts();
    while (!DrawDone) {
        OSSleepThread(&FinishQueue);
    }
    OSRestoreInterrupts(enabled);
}

void fn_80157F44(void) {
    CHECK_GXBEGIN(566, "fn_80157F44");
    __gxtu_GXSetDrawDone();
    __gxtu_GXWaitDrawDone();
}

void fn_80157FC4(void) {
    CHECK_GXBEGIN(601, "fn_80157FC4");
    GX_WRITE_RAS_REG(__GXData->peCtrl);
    __GXData->bpSentNot = 0;
}



#if DEBUG



#endif

void fn_80157FE8(GXCompare func, u8 threshold) {
    u32 reg;

    reg = (func << 8) | threshold;
    GX_SET_PE_REG(3, reg);
}

void fn_80157FFC(GXAlphaReadMode mode) {
    u32 reg;

    reg = 0;
    SET_REG_FIELD(693, reg, 2, 0, mode);
    SET_REG_FIELD(693, reg, 1, 2, 1);
    GX_SET_PE_REG(4, reg);
}

void fn_8015801C(GXBool update_enable) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(704, reg, 1, 4, update_enable);
    GX_SET_PE_REG(1, reg);
}

void fn_80158034(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(720, reg, 1, 0, (type == GX_BM_BLEND) || (type == GX_BM_SUBTRACT));
    SET_REG_FIELD(721, reg, 1, 11, (type == GX_BM_SUBTRACT));
    SET_REG_FIELD(723, reg, 1, 1, (type == GX_BM_LOGIC));
    SET_REG_FIELD(724, reg, 4, 12, op);
    SET_REG_FIELD(725, reg, 3, 8, src_factor);
    SET_REG_FIELD(726, reg, 3, 5, dst_factor);
    SET_REG_FIELD(726, reg, 8, 24, 0x41);
    GX_SET_PE_REG(1, reg);
}

void fn_80158098(GXBool update_enable) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(738, reg, 1, 3, update_enable);
    GX_SET_PE_REG(1, reg);
}

void fn_801580B0(GXBool enable, u8 alpha) {
    u32 reg = 0;

    SET_REG_FIELD(747, reg, 8, 0, alpha);
    SET_REG_FIELD(748, reg, 1, 8, enable);
    GX_SET_PE_REG(2, reg);
}

void fn_801580D4(GXBool dither) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(758, reg, 1, 2, dither);
    GX_SET_PE_REG(1, reg);
}

void fn_801580EC(GXBool compare_enable, GXCompare func, GXBool update_enable) {
    u32 reg = 0;

    SET_REG_FIELD(767, reg, 1, 0, compare_enable);
    SET_REG_FIELD(768, reg, 3, 1, func);
    SET_REG_FIELD(769, reg, 1, 4, update_enable);
    GX_SET_PE_REG(0, reg);
}

void fn_8015810C(u16 x, u16 y, u32* color) {
    u32 addr = (u32)OSPhysicalToUncached(0x08000000);

    SET_REG_FIELD(792, addr, 10, 2, x);
    SET_REG_FIELD(793, addr, 10, 12, y);
    SET_REG_FIELD(793, addr, 2, 22, 0);
    *color = *(u32*)addr;
}



void fn_80158130(u16 x, u16 y, u32* z) {
    u32 addr = (u32)OSPhysicalToUncached(0x08000000);

    SET_REG_FIELD(812, addr, 10, 2, x);
    SET_REG_FIELD(813, addr, 10, 12, y);
    SET_REG_FIELD(813, addr, 2, 22, 1);
    *z = *(u32*)addr;
}



GXDrawSyncCallback fn_80158154(GXDrawSyncCallback cb) {
    GXDrawSyncCallback oldcb;
    BOOL enabled;

    oldcb = TokenCB;
    enabled = OSDisableInterrupts();
    TokenCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

static void fn_80158198(__OSInterrupt interrupt, OSContext* context) {
    u16 token;
    OSContext exceptionContext;
    u32 reg;

    token = GX_GET_PE_REG(7);
    if (TokenCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        TokenCB(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(0, reg, 1, 2, 1);
    GX_SET_PE_REG(5, reg);
}

GXDrawDoneCallback fn_80158220(GXDrawDoneCallback cb) {
    GXDrawDoneCallback oldcb;
    BOOL enabled;

    oldcb = DrawDoneCB;
    enabled = OSDisableInterrupts();
    DrawDoneCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

static void fn_80158264(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(0, reg, 1, 3, 1);
    GX_SET_PE_REG(5, reg);
    DrawDone = 1;
    if (DrawDoneCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        DrawDoneCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&FinishQueue);
}

void __GXPEInit(void) {
    u32 reg;
    __OSSetInterruptHandler(0x12, fn_80158198);
    __OSSetInterruptHandler(0x13, fn_80158264);
    OSInitThreadQueue(&FinishQueue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(0, reg, 1, 2, 1);
    SET_REG_FIELD(0, reg, 1, 3, 1);
    SET_REG_FIELD(0, reg, 1, 0, 1);
    SET_REG_FIELD(0, reg, 1, 1, 1);
    GX_SET_PE_REG(5, reg);
}




