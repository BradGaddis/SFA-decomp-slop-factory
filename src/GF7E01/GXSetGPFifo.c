#include <stddef.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

extern GXBool lbl_803868C4;
extern __GXFifoObj *lbl_803868B8;
extern __GXFifoObj *lbl_803868BC;
void GXSetGPFifo(GXFifoObj* fifo);
void fn_80156BD0(u8 en);
void fn_80156BAC(void);
void fn_80156B88(void);
void fn_80156C04(u8 hiWatermarkEn, u8 loWatermarkEn);
void fn_80156C34(u8 hiWatermarkClr, u8 loWatermarkClr);

void GXSetGPFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();
#if SDK_REVISION >= 2
    u32 stbtmp;
#endif

    fn_80156BAC();
    fn_80156C04(0, 0);
    lbl_803868BC = realFifo;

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

    fn_8012D470();

    if (lbl_803868B8 == lbl_803868BC) {
        lbl_803868C4 = GX_TRUE;
        fn_80156C04(1, 0);
        fn_80156BD0(1);
    } else {
        lbl_803868C4 = GX_FALSE;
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
