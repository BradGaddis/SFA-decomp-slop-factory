#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void __GXXfVtxSpecs(void);

static inline void __GXXfVtxSpecs(void);

static inline void __GXXfVtxSpecs(void) {
    u32 nCols = 0;
    u32 nNrm;
    u32 nTex;
    u32 reg;

    nNrm = __GXData->hasBiNrms ? 2 : __GXData->hasNrms ? 1 : 0;

#ifdef DEBUG
    nCols = GET_REG_FIELD(__GXData->vcdLo, 2, 13) ? 1 : 0;
    nCols += GET_REG_FIELD(__GXData->vcdLo, 2, 15) ? 1 : 0;
#else
    nCols = 33 - __cntlzw(GET_REG_FIELD(__GXData->vcdLo, 4, 13));
    nCols /= 2;
#endif

#ifdef DEBUG
    nTex = 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 0) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 2) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 4) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 6) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 8) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 10) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 12) ? 1 : 0;
    nTex += GET_REG_FIELD(__GXData->vcdHi, 2, 14) ? 1 : 0;
#else
    nTex = 33 - __cntlzw(GET_REG_FIELD(__GXData->vcdHi, 16, 0));
    nTex /= 2;
#endif

    reg = (nCols) | (nNrm << 2) | (nTex << 4);
    GX_WRITE_XF_REG(8, reg);
    __GXData->bpSentNot = 1;
}

void fn_80156FE0(void) {
    GX_WRITE_SOME_REG4(8, 0x50, __GXData->vcdLo, -12);
    GX_WRITE_SOME_REG4(8, 0x60, __GXData->vcdHi, -12);
    __GXXfVtxSpecs();
}
