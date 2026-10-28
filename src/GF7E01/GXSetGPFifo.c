#include "types.h"

typedef struct __GXFifoObj {
    u8 *base;
    u8 *top;
    u32 size;
    u32 hiWatermark;
    u32 loWatermark;
    void *rdPtr;
    void *wrPtr;
    s32 count;
    u8 bind_cpu;
    u8 bind_gp;
} __GXFifoObj;

#define GX_SET_CP_REG(offset, val) \
    (*(volatile u16 *) ((volatile u16 *) (__cpReg) + (offset)) = val)

extern BOOL OSDisableInterrupts();
extern void OSRestoreInterrupts(BOOL);
extern void fn_8012D470();
extern void fn_80156B88();
extern void fn_80156BAC();
extern void fn_80156BD0(u32);
extern void fn_80156C04(u32, u32);
extern void fn_80156C34(u32, u32);

#define PPCSync fn_8012D470
#define __GXFifoReadEnable fn_80156B88
#define __GXFifoReadDisable fn_80156BAC
#define __GXFifoLink fn_80156BD0
#define __GXWriteFifoIntEnable fn_80156C04
#define __GXWriteFifoIntReset fn_80156C34
extern void *__cpReg;
extern __GXFifoObj *lbl_803868B8;
extern __GXFifoObj *lbl_803868BC;
extern u8 lbl_803868C4;

void GXSetGPFifo(void *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *) fifo;
    BOOL enabled = OSDisableInterrupts();

    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);
    lbl_803868BC = realFifo;

    GX_SET_CP_REG(16, (u32) realFifo->base & 0xFFFF);
    GX_SET_CP_REG(18, (u32) realFifo->top & 0xFFFF);
    GX_SET_CP_REG(24, realFifo->count & 0xFFFF);
    GX_SET_CP_REG(26, (u32) realFifo->wrPtr & 0xFFFF);
    GX_SET_CP_REG(28, (u32) realFifo->rdPtr & 0xFFFF);
    GX_SET_CP_REG(20, (u32) realFifo->hiWatermark & 0xFFFF);
    GX_SET_CP_REG(22, (u32) realFifo->loWatermark & 0xFFFF);
    GX_SET_CP_REG(17, ((u32) realFifo->base & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(19, ((u32) realFifo->top & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(25, realFifo->count >> 16);
    GX_SET_CP_REG(27, ((u32) realFifo->wrPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32) realFifo->rdPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(21, (u32) realFifo->hiWatermark >> 16);
    GX_SET_CP_REG(23, (u32) realFifo->loWatermark >> 16);

    PPCSync();

    if (lbl_803868B8 == lbl_803868BC) {
        lbl_803868C4 = 1;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        lbl_803868C4 = 0;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }

    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}
