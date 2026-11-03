#include <stddef.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

extern __GXFifoObj *CPUFifo;
extern __GXFifoObj *GPFifo;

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
