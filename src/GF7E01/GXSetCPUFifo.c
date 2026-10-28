#include <dolphin.h>
#include "__gx.h"

extern __GXFifoObj *lbl_803868B8;
extern __GXFifoObj *lbl_803868BC;
extern u8 lbl_803868C4;
extern void fn_8012D470(void);
extern void fn_80156BD0(u32);
extern void fn_80156C04(u32, u32);
extern void fn_80156C34(u32, u32);

#define CPUFifo lbl_803868B8
#define GPFifo lbl_803868BC
#define CPGPLinked lbl_803868C4
#define PPCSync fn_8012D470
#define __GXFifoLink fn_80156BD0
#define __GXWriteFifoIntEnable fn_80156C04
#define __GXWriteFifoIntReset fn_80156C34

void GXSetCPUFifo(GXFifoObj *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *) fifo;
    BOOL enabled = OSDisableInterrupts();

    CPUFifo = realFifo;
    if (CPUFifo == GPFifo) {
        u32 reg = 0;

        GX_SET_PI_REG(3, (u32) realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32) realFifo->top & 0x3FFFFFFF);

        SET_REG_FIELD(691, reg, 21, 5, (u32) realFifo->wrPtr >> 5);
        SET_REG_FIELD(691, reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);

        CPGPLinked = GX_TRUE;

        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        u32 reg;

        if (CPGPLinked) {
            __GXFifoLink(0);
            CPGPLinked = GX_FALSE;
        }

        __GXWriteFifoIntEnable(0, 0);
        reg = 0;
        GX_SET_PI_REG(3, (u32) realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32) realFifo->top & 0x3FFFFFFF);
        SET_REG_FIELD(726, reg, 21, 5, (u32) realFifo->wrPtr >> 5);
        SET_REG_FIELD(726, reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);
    }

    PPCSync();
    OSRestoreInterrupts(enabled);
}
