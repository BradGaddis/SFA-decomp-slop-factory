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

void fn_8015AE80(u32 index, u32 a, u32 b, u32 c, u32 d) {
    u32 reg = __GXData->teva[index];

    reg = __rlwimi(reg, a, 13, 16, 18);
    reg = __rlwimi(reg, b, 10, 19, 21);
    reg = __rlwimi(reg, c, 7, 22, 24);
    reg = __rlwimi(reg, d, 4, 25, 27);
    GX_WRITE_RAS_REG(reg);
    __GXData->teva[index] = reg;
    __GXData->bpSentNot = 0;
}
