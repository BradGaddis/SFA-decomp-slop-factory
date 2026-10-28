#include <dolphin.h>
#include "__gx.h"

extern __GXFifoObj *lbl_803868B8;
extern __GXFifoObj *lbl_803868BC;
extern void fn_801567CC(GXFifoObj *, void *, void *);
extern void fn_8015683C(GXFifoObj *, u32, u32);

#define CPUFifo lbl_803868B8
#define GPFifo lbl_803868BC
#define GXInitFifoPtrs fn_801567CC
#define GXInitFifoLimits fn_8015683C

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size) {
    __GXFifoObj *realFifo = (__GXFifoObj *) fifo;

    realFifo->base = base;
    realFifo->top = (u8 *) base + size - 4;
    realFifo->size = size;
    realFifo->count = 0;
    GXInitFifoLimits(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    GXInitFifoPtrs(fifo, base, base);
}
