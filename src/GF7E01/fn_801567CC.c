#include <dolphin.h>
#include "__gx.h"


void fn_801567CC(GXFifoObj *fifo, void *readPtr, void *writePtr) {
    __GXFifoObj *realFifo = (__GXFifoObj *) fifo;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    realFifo->rdPtr = readPtr;
    realFifo->wrPtr = writePtr;
    realFifo->count = (u8 *) writePtr - (u8 *) readPtr;
    if (realFifo->count < 0) {
        realFifo->count += realFifo->size;
    }
    OSRestoreInterrupts(enabled);
}
