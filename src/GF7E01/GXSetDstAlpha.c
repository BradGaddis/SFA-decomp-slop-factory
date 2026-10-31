#include "types.h"

typedef struct {
    u16 vNumNot; u16 bpSentNot; u16 vNum; u16 vLim;
    u32 cpEnable; u32 cpStatus; u32 cpClr; u32 vcdLo; u32 vcdHi;
    u32 vatA[8]; u32 vatB[8]; u32 vatC[8];
    u32 lpSize; u32 matIdxA; u32 matIdxB;
    u32 indexBase[4]; u32 indexStride[4];
    u32 ambColor[2]; u32 matColor[2];
    u32 suTs0[8]; u32 suTs1[8]; u32 suScis0; u32 suScis1;
    u32 tref[8]; u32 iref; u32 bpMask; u32 IndTexScale0; u32 IndTexScale1;
    u32 tevc[16]; u32 teva[16]; u32 tevKsel[8];
    u32 cmode0; u32 cmode1; u32 zmode; u32 peCtrl;
} GXData;

typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGFifo_t;
#define GXWGFifo (*(volatile GXWGFifo_t*) 0xCC008000)
#define GX_WRITE_U8(ub) (GXWGFifo.u8 = (u8) (ub))
#define GX_WRITE_U32(ui) (GXWGFifo.u32 = (u32) (ui))
#define GX_WRITE_RAS_REG(value) do { GX_WRITE_U8(0x61); GX_WRITE_U32(value); } while (0)

extern GXData* const __GXData;

void GXSetDstAlpha(u8 arg0, u8 arg1) {
    u32 reg = __GXData->cmode1;

    reg = __rlwimi(reg, arg1, 0, 24, 31);
    reg = __rlwimi(reg, arg0, 8, 23, 23);
    GX_WRITE_RAS_REG(reg);
    __GXData->cmode1 = reg;
    __GXData->bpSentNot = 0;
}
