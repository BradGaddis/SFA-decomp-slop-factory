/* GXFifo.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015662C-0x80156D74 (1864 bytes)
 * covers these retail split units, in order:
 *   0x8015662C  fn_8015662C
 *   0x80156760  GXInitFifoBase
 *   0x801567CC  fn_801567CC
 *   0x8015683C  fn_8015683C
 *   0x80156848  GXSetCPUFifo
 *   0x80156970  GXSetGPFifo
 *   0x80156AE8  fn_80156AE8
 *   0x80156AF0  fn_80156AF0
 *   0x80156AF8  fn_80156AF8
 *   0x80156B3C  __GXFifoInit
 *   0x80156B88  fn_80156B88
 *   0x80156BAC  fn_80156BAC
 *   0x80156BD0  fn_80156BD0
 *   0x80156C04  fn_80156C04
 *   0x80156C34  fn_80156C34
 *   0x80156C64  fn_80156C64
 *   0x80156D64  fn_80156D64
 *   0x80156D6C  fn_80156D6C
 */
#define OSGetCurrentThread fn_80135E0C
#define OSResumeThread fn_8013684C
#define OSSuspendThread fn_80136AD4
#define PPCSync fn_8012D470

#include <stddef.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

static inline void __gxtu_GXOverflowHandler(__OSInterrupt interrupt, OSContext* context);
 void fn_80156B88(void);
GXFifoObj* fn_80156D6C(void);
 void fn_80156BAC(void);
 void fn_80156BD0(u8 en);
static inline void __gxtu_GXBreakPointHandler(__OSInterrupt interrupt, OSContext* context);
 void fn_80156C04(u8 hiWatermarkEn, u8 loWatermarkEn);
void GXSetCPUFifo(GXFifoObj* fifo);
GXBreakPtCallback fn_80156AF8(GXBreakPtCallback cb);
void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size);
static inline void __gxtu_GXUnderflowHandler(s16 interrupt, OSContext* context);
 void fn_8015662C(__OSInterrupt interrupt, OSContext* context);
void fn_8015683C(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark);
u32 fn_80156AF0(const GXFifoObj* fifo);
void __GXFifoInit(void);
void fn_80156C64(void);
 void fn_80156C34(u8 hiWatermarkClr, u8 loWatermarkClr);
void GXSetGPFifo(GXFifoObj* fifo);
void fn_801567CC(GXFifoObj* fifo, void* readPtr, void* writePtr);
void* fn_80156AE8(const GXFifoObj* fifo);
GXFifoObj* fn_80156D64(void);


extern OSThread* lbl_803868C0;
extern GXBool lbl_803868C4;
extern BOOL lbl_803868C8;
extern GXBreakPtCallback lbl_803868CC;
extern u32 lbl_803868D0;
extern __GXFifoObj* lbl_803868B8;
extern __GXFifoObj* lbl_803868BC;

#define __GXCurrentThread lbl_803868C0
#define CPGPLinked lbl_803868C4
#define GXOverflowSuspendInProgress lbl_803868C8
#define BreakPointCB lbl_803868CC
#define __GXOverflowCount lbl_803868D0
#define CPUFifo lbl_803868B8
#define GPFifo lbl_803868BC

#if DEBUG
static BOOL IsWGPipeRedirected;
#endif



static void fn_80156B88(void);
static void fn_80156BAC(void);
static void fn_80156BD0(u8 en);
static void fn_80156C04(u8 hiWatermarkEn, u8 loWatermarkEn);
static void fn_80156C34(u8 hiWatermarkClr, u8 loWatermarkClr);

#if DEBUG
static char __data_0[] = "[__gxtu_GXOverflowHandler]";
#endif

static inline void __gxtu_GXOverflowHandler(__OSInterrupt interrupt, OSContext* context) {
#if DEBUG
    if (__gxVerif->verifyLevel > GX_WARN_SEVERE) {
        OSReport(__data_0);
    }
#endif
    ASSERTLINE(LINE(377, 377, 381), !GXOverflowSuspendInProgress);

    __GXOverflowCount++;
    fn_80156C04(0, 1);
    fn_80156C34(1, 0);
    GXOverflowSuspendInProgress = TRUE;

#if DEBUG
    if (__gxVerif->verifyLevel > GX_WARN_SEVERE) {
        OSReport("[__gxtu_GXOverflowHandler Sleeping]");
    }
#endif
    OSSuspendThread(__GXCurrentThread);
}

static inline void __gxtu_GXUnderflowHandler(s16 interrupt, OSContext* context) {
#if DEBUG
    if (__gxVerif->verifyLevel > GX_WARN_SEVERE) {
        OSReport("[__gxtu_GXUnderflowHandler]");
    }
#endif
    ASSERTLINE(LINE(419, 419, 423), GXOverflowSuspendInProgress);

    OSResumeThread(__GXCurrentThread);
    GXOverflowSuspendInProgress = FALSE;
    fn_80156C34(1, 1);
    fn_80156C04(1, 0);
}

#define SOME_SET_REG_MACRO(reg, size, shift, val)                                                   \
	do {                                                                                            \
		(reg) = (u32)__rlwimi((u32)(reg), (val), (shift), (32 - (shift) - (size)), (31 - (shift))); \
	} while (0);

static inline void __gxtu_GXBreakPointHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;

    SOME_SET_REG_MACRO(__GXData->cpEnable, 1, 5, 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
    if (BreakPointCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        BreakPointCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

static void fn_8015662C(__OSInterrupt interrupt, OSContext* context) {
    __GXData->cpStatus = GX_GET_CP_REG(0);
    if (GET_REG_FIELD(__GXData->cpEnable, 1, 3) && GET_REG_FIELD(__GXData->cpStatus, 1, 1)) {
        __gxtu_GXUnderflowHandler(interrupt, context);
    }
    if (GET_REG_FIELD(__GXData->cpEnable, 1, 2) && GET_REG_FIELD(__GXData->cpStatus, 1, 0)) {
        __gxtu_GXOverflowHandler(interrupt, context);
    }
    if (GET_REG_FIELD(__GXData->cpEnable, 1, 5) && GET_REG_FIELD(__GXData->cpStatus, 1, 4)) {
        __gxtu_GXBreakPointHandler(interrupt, context);
    }
}

void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    ASSERTMSGLINE(LINE(542, 542, 546), realFifo != CPUFifo,     "GXInitFifoBase: fifo is attached to CPU");
    ASSERTMSGLINE(LINE(544, 544, 548), realFifo != GPFifo,      "GXInitFifoBase: fifo is attached to GP");
    ASSERTMSGLINE(LINE(546, 546, 550), ((u32)base & 0x1F) == 0, "GXInitFifoBase: base must be 32B aligned");
    ASSERTMSGLINE(LINE(548, 548, 552), base != NULL,            "GXInitFifoBase: base pointer is NULL");
    ASSERTMSGLINE(LINE(550, 550, 554), (size & 0x1F) == 0,      "GXInitFifoBase: size must be 32B aligned");
    ASSERTMSGLINE(LINE(552, 552, 556), size >= 0x10000,         "GXInitFifoBase: fifo is not large enough");

    realFifo->base = base;
    realFifo->top = (u8*)base + size - 4;
    realFifo->size = size;
    realFifo->count = 0;
    fn_8015683C(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    fn_801567CC(fifo, base, base);
}

void fn_801567CC(GXFifoObj* fifo, void* readPtr, void* writePtr) {
    __GXFifoObj* realFifo = (__GXFifoObj *)fifo;
    BOOL enabled;

    ASSERTMSGLINE(LINE(592, 592, 596), realFifo != CPUFifo,         "fn_801567CC: fifo is attached to CPU");
    ASSERTMSGLINE(LINE(594, 594, 598), realFifo != GPFifo,          "fn_801567CC: fifo is attached to GP");
    ASSERTMSGLINE(LINE(596, 596, 600), ((u32)readPtr & 0x1F) == 0,  "fn_801567CC: readPtr not 32B aligned");
    ASSERTMSGLINE(LINE(598, 598, 602), ((u32)writePtr & 0x1F) == 0, "fn_801567CC: writePtr not 32B aligned");
    ASSERTMSGLINE(LINE(601, 601, 605), realFifo->base <= readPtr && readPtr < realFifo->top,   "fn_801567CC: readPtr not in fifo range");
    ASSERTMSGLINE(LINE(604, 604, 608), realFifo->base <= writePtr && writePtr < realFifo->top, "fn_801567CC: writePtr not in fifo range");

    enabled = OSDisableInterrupts();
    realFifo->rdPtr = readPtr;
    realFifo->wrPtr = writePtr;
    realFifo->count = (u8*)writePtr - (u8*)readPtr;
    if (realFifo->count < 0) {
        realFifo->count += realFifo->size;
    }
    OSRestoreInterrupts(enabled);
}

void fn_8015683C(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    ASSERTMSGLINE(LINE(641, 641, 645), realFifo != GPFifo,        "fn_8015683C: fifo is attached to GP");
    ASSERTMSGLINE(LINE(643, 643, 647), (hiWatermark & 0x1F) == 0, "fn_8015683C: hiWatermark not 32B aligned");
    ASSERTMSGLINE(LINE(645, 645, 649), (loWatermark & 0x1F) == 0, "fn_8015683C: loWatermark not 32B aligned");
    ASSERTMSGLINE(LINE(647, 647, 651), hiWatermark < realFifo->top - realFifo->base, "fn_8015683C: hiWatermark too large");
    ASSERTMSGLINE(LINE(649, 649, 653), loWatermark < hiWatermark, "fn_8015683C: hiWatermark below lo watermark");

    realFifo->hiWatermark = hiWatermark;
    realFifo->loWatermark = loWatermark;
}

#define GX_SET_PI_REG(offset, val) (*(volatile u32*)((volatile u32*)(__piReg) + (offset)) = val)

// NONMATCHING DEBUG
void GXSetCPUFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();

    CPUFifo = realFifo;
    if (CPUFifo == GPFifo) {
        u32 reg = 0;

        GX_SET_PI_REG(3, (u32)realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)realFifo->top & 0x3FFFFFFF);

        SET_REG_FIELD(LINE(691, 691, 695), reg, 21, 5, (u32)realFifo->wrPtr >> 5);
        SET_REG_FIELD(LINE(691, 691, 695), reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);

        CPGPLinked = GX_TRUE;

        fn_80156C34(1, 1);
        fn_80156C04(1, 0);
        fn_80156BD0(1);
    } else {
        u32 reg;

        if (CPGPLinked) {
            fn_80156BD0(0);
            CPGPLinked = GX_FALSE;
        }

        fn_80156C04(0, 0);
        reg = 0;
        GX_SET_PI_REG(3, (u32)realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)realFifo->top & 0x3FFFFFFF);
        SET_REG_FIELD(LINE(726, 726, 730), reg, 21, 5, (u32)realFifo->wrPtr >> 5);
        SET_REG_FIELD(LINE(726, 726, 730), reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);
    }

    PPCSync();
    OSRestoreInterrupts(enabled);
}

void GXSetGPFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();
#if SDK_REVISION >= 2
    u32 stbtmp;
#endif

    fn_80156BAC();
    fn_80156C04(0, 0);
    GPFifo = realFifo;

    GX_SET_CP_REG(16, (u32)realFifo->base & 0xFFFF);
    GX_SET_CP_REG(18, (u32)realFifo->top & 0xFFFF);
    GX_SET_CP_REG(24, realFifo->count & 0xFFFF);
    GX_SET_CP_REG(26, (u32)realFifo->wrPtr & 0xFFFF);
    GX_SET_CP_REG(28, (u32)realFifo->rdPtr & 0xFFFF);
    GX_SET_CP_REG(20, (u32)realFifo->hiWatermark & 0xFFFF);
    GX_SET_CP_REG(22, (u32)realFifo->loWatermark & 0xFFFF);
    GX_SET_CP_REG(17, ((u32)realFifo->base & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(19, ((u32)realFifo->top & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(25, realFifo->count >> 16);
    GX_SET_CP_REG(27, ((u32)realFifo->wrPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32)realFifo->rdPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(21, (u32)realFifo->hiWatermark >> 16);
    GX_SET_CP_REG(23, (u32)realFifo->loWatermark >> 16);

    PPCSync();

    if (CPUFifo == GPFifo) {
        CPGPLinked = GX_TRUE;
        fn_80156C04(1, 0);
        fn_80156BD0(1);
    } else {
        CPGPLinked = GX_FALSE;
        fn_80156C04(0, 0);
        fn_80156BD0(0);
    }

#if SDK_REVISION >= 2
    stbtmp = __GXData->cpEnable;
    SET_REG_FIELD(0, stbtmp, 1, 1, 0);
    SET_REG_FIELD(0, stbtmp, 1, 5, 0);
    GX_SET_CP_REG(1, stbtmp);
    GX_SET_CP_REG(1, __GXData->cpEnable);
#endif
    fn_80156C34(1, 1);
    fn_80156B88();
    OSRestoreInterrupts(enabled);
}

#define SOME_MACRO1(fifo) \
do { \
    u32 temp = GX_GET_CP_REG(29) << 16; \
    temp |= GX_GET_CP_REG(28); \
    fifo->rdPtr = OSPhysicalToCached(temp); \
} while (0)

#define SOME_MACRO2(fifo) \
do { \
    u32 temp = GX_GET_CP_REG(25) << 16; \
    temp |= GX_GET_CP_REG(24); \
    fifo->count = temp; \
} while (0)

#if SDK_REVISION >= 2



#endif













void* fn_80156AE8(const GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    return realFifo->base;
}

u32 fn_80156AF0(const GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    return realFifo->size;
}



GXBreakPtCallback fn_80156AF8(GXBreakPtCallback cb) {
    GXBreakPtCallback oldcb = BreakPointCB;
    BOOL enabled = OSDisableInterrupts();

    BreakPointCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}






void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, fn_8015662C);
    __OSUnmaskInterrupts(0x4000);
    __GXCurrentThread = OSGetCurrentThread();
    GXOverflowSuspendInProgress = FALSE;
    CPUFifo = NULL;
    GPFifo = NULL;
}

static void fn_80156B88(void) {
    SET_REG_FIELD(0, __GXData->cpEnable, 1, 0, 1);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

static void fn_80156BAC(void) {
    SET_REG_FIELD(0, __GXData->cpEnable, 1, 0, 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

static void fn_80156BD0(u8 en) {
    SET_REG_FIELD(LINE(1242, 1242, 1299), __GXData->cpEnable, 1, 4, (en != 0) ? 1 : 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

static void fn_80156C04(u8 hiWatermarkEn, u8 loWatermarkEn) {
    SET_REG_FIELD(LINE(1264, 1264, 1321), __GXData->cpEnable, 1, 2, hiWatermarkEn);
    SET_REG_FIELD(LINE(1265, 1265, 1322), __GXData->cpEnable, 1, 3, loWatermarkEn);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

static void fn_80156C34(u8 hiWatermarkClr, u8 loWatermarkClr) {
    SET_REG_FIELD(LINE(1288, 1288, 1345), __GXData->cpClr, 1, 0, hiWatermarkClr);
    SET_REG_FIELD(LINE(1289, 1289, 1346), __GXData->cpClr, 1, 1, loWatermarkClr);
    GX_SET_CP_REG(2, __GXData->cpClr);
}



void fn_80156C64(void) {
    GXFifoObj dummyFifo;
    GXFifoObj* gpFifo;
    GXFifoObj* cpuFifo;
    void* base;

    gpFifo = fn_80156D6C();
    if (gpFifo == (GXFifoObj*)NULL)
        return;

    cpuFifo = fn_80156D64();
    base = fn_80156AE8(gpFifo);

    dummyFifo = *gpFifo;
    fn_801567CC(&dummyFifo, base, base);
    GXSetGPFifo(&dummyFifo);
    if (cpuFifo == gpFifo) {
        GXSetCPUFifo(&dummyFifo);
    }
    fn_801567CC(gpFifo, base, base);
    GXSetGPFifo(gpFifo);
    if (cpuFifo == gpFifo) {
        GXSetCPUFifo(cpuFifo);
    }
}





GXFifoObj* fn_80156D64(void) {
    return (GXFifoObj*)CPUFifo;
}

GXFifoObj* fn_80156D6C(void) {
    return (GXFifoObj*)GPFifo;
}





// NONMATCHING


// NONMATCHING

