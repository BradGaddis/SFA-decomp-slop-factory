#include <stddef.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

extern GXBool lbl_803868C4;
extern __GXFifoObj *lbl_803868B8;
extern __GXFifoObj *lbl_803868BC;
void GXSetCPUFifo(GXFifoObj* fifo);
void fn_80156BD0(u8 en);
void fn_80156C04(u8 hiWatermarkEn, u8 loWatermarkEn);
void fn_80156C34(u8 hiWatermarkClr, u8 loWatermarkClr);

void GXSetCPUFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();

    lbl_803868B8 = realFifo;
    if (lbl_803868B8 == lbl_803868BC) {
        u32 reg = 0;

        GX_SET_PI_REG(3, (u32)realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)realFifo->top & 0x3FFFFFFF);

        SET_REG_FIELD(LINE(691, 691, 695), reg, 21, 5, (u32)realFifo->wrPtr >> 5);
        SET_REG_FIELD(LINE(691, 691, 695), reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);

        lbl_803868C4 = GX_TRUE;

        fn_80156C34(1, 1);
        fn_80156C04(1, 0);
        fn_80156BD0(1);
    } else {
        u32 reg;

        if (lbl_803868C4) {
            fn_80156BD0(0);
            lbl_803868C4 = GX_FALSE;
        }

        fn_80156C04(0, 0);
        reg = 0;
        GX_SET_PI_REG(3, (u32)realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)realFifo->top & 0x3FFFFFFF);
        SET_REG_FIELD(LINE(726, 726, 730), reg, 21, 5, (u32)realFifo->wrPtr >> 5);
        SET_REG_FIELD(LINE(726, 726, 730), reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);
    }

    fn_8012D470();
    OSRestoreInterrupts(enabled);
}
