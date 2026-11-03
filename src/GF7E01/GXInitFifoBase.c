#include <stddef.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

extern OSThread* __GXCurrentThread;
extern GXBool CPGPLinked;
extern BOOL GXOverflowSuspendInProgress;
extern GXBreakPtCallback BreakPointCB;
extern u32 __GXOverflowCount;

#if DEBUG
extern BOOL IsWGPipeRedirected;
#endif

extern __GXFifoObj* CPUFifo;
extern __GXFifoObj* GPFifo;
extern void* __GXCurrentBP;

extern void __GXFifoReadEnable(void);
extern void __GXFifoReadDisable(void);
extern void __GXFifoLink(u8 en);
extern void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn);
extern void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr);

#if DEBUG
extern char __data_0[];
#endif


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
