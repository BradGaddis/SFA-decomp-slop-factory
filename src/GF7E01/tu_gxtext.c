/*
 * tu_gxtex -- 0x8015A304..0x8015ACEC (8 functions, one translation unit)
 *
 * Reconstructed from the shipped Dolphin SDK sources:
 *   src/sdk/gx/GXTexture.c  tail (GXSetTexCoordBias .. __GXSetTmemConfig)
 *   src/sdk/gx/GXBump.c     head (GXSetTevIndirect .. GXSetIndTexOrder)
 *
 * Retail names are the splitter's fn_<addr> placeholders; the SDK name of each
 * function is given above its definition.  The declarations below mirror
 * src/sdk/gx/__gx.h and include/dolphin/gx; they are inlined here because this
 * unit is compiled as a game-library object (no -Iinclude/libc, no -i src/sdk/gx).
 */
#include "types.h"

/* ------------------------------------------------------------------ */
/* <dolphin/gx/GXVert.h> FIFO access                                    */
/* ------------------------------------------------------------------ */
typedef struct PPCWGPipe {
    union {
        u8 u8;
        u16 u16;
        u32 u32;
        s8 s8;
        s16 s16;
        s32 s32;
        f32 f32;
    };
} PPCWGPipe;

/* include/dolphin/gx/GXVert.h: the FIFO is a named volatile object bound to a
 * fixed address.  Declaring it as a named object (rather than a cast pointer)
 * is what lets the scheduler move the __GXData loads above the FIFO stores. */
#define GXFIFO_ADDR 0xCC008000
#define AT_ADDRESS(addr) : (addr)
volatile PPCWGPipe GXWGFifo AT_ADDRESS(GXFIFO_ADDR);

#define GX_LOAD_BP_REG 0x61

/* ------------------------------------------------------------------ */
/* src/sdk/gx/__gx.h                                                    */
/* ------------------------------------------------------------------ */
#define GX_WRITE_U8(ub) (GXWGFifo.u8 = (u8)(ub))
#define GX_WRITE_U32(ui) (GXWGFifo.u32 = (u32)(ui))

#define GX_WRITE_RAS_REG(value) \
    do {                        \
        GX_WRITE_U8(GX_LOAD_BP_REG); \
        GX_WRITE_U32(value);    \
    } while (0)

/* GXBump.c's DEBUG-only verifier wrapper is the same two writes at NDEBUG. */
#define GX_WRITE_SOME_REG5(a, b) \
    do {                         \
        GX_WRITE_U8(a);          \
        GX_WRITE_U32(b);         \
    } while (0)

#define GET_REG_FIELD(reg, size, shift) ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

#define SET_REG_FIELD(line, reg, size, shift, val)                                   \
    do {                                                                             \
        (reg) = ((u32)__rlwimi((u32)(reg), (val), (shift), 32 - (shift) - (size),    \
                               31 - (shift)));                                       \
    } while (0)

/* GX texture / tlut region objects: 16 bytes each (see GXStruct.h). */
typedef struct GXTexRegion {
    u32 image1;
    u32 image2;
    u16 sizeEven;
    u16 sizeOdd;
    u8 is32bMipmap;
    u8 isCached;
} GXTexRegion;

typedef struct GXTlutObj {
    u32 tlut;
    u32 loadTlut0;
    u16 numEntries;
} GXTlutObj;

typedef struct GXTlutRegion {
    u32 loadTlut1;
    GXTlutObj tlutObj;
} GXTlutRegion;

/* GXData -- field offsets are the retail ones (suTs0 = 0xB8, iref = 0x120,
 * IndTexScale0 = 0x128, genMode = 0x204, tImage0 = 0x514, texmapId = 0x554,
 * tcsManEnab = 0x594, dirtyState = 0x5AC). */
typedef struct GXData_struct {
    u16 vNumNot;
    u16 bpSentNot;
    u16 vNum;
    u16 vLim;
    u32 cpEnable;
    u32 cpStatus;
    u32 cpClr;
    u32 vcdLo;
    u32 vcdHi;
    u32 vatA[8];
    u32 vatB[8];
    u32 vatC[8];
    u32 lpSize;
    u32 matIdxA;
    u32 matIdxB;
    u32 indexBase[4];
    u32 indexStride[4];
    u32 ambColor[2];
    u32 matColor[2];
    u32 suTs0[8];
    u32 suTs1[8];
    u32 suScis0;
    u32 suScis1;
    u32 tref[8];
    u32 iref;
    u32 bpMask;
    u32 IndTexScale0;
    u32 IndTexScale1;
    u32 tevc[16];
    u32 teva[16];
    u32 tevKsel[8];
    u32 cmode0;
    u32 cmode1;
    u32 zmode;
    u32 peCtrl;
    u32 cpDispSrc;
    u32 cpDispSize;
    u32 cpDispStride;
    u32 cpDisp;
    u32 cpTexSrc;
    u32 cpTexSize;
    u32 cpTexStride;
    u32 cpTex;
    u8 cpTexZ;
    u32 genMode;
    GXTexRegion TexRegions0[8];
    GXTexRegion TexRegions1[8];
    GXTexRegion TexRegions2[8];
    GXTlutRegion TlutRegions[20];
    GXTexRegion* (*texRegionCallback)(void*, u32);
    GXTlutRegion* (*tlutRegionCallback)(u32);
    u32 nrmType;
    u8 hasNrms;
    u8 hasBiNrms;
    u32 projType;
    f32 projMtx[6];
    f32 vpLeft;
    f32 vpTop;
    f32 vpWd;
    f32 vpHt;
    f32 vpNearz;
    f32 vpFarz;
    f32 zOffset;
    f32 zScale;
    u32 tImage0[8];
    u32 tMode0[8];
    u32 texmapId[16];
    u32 tcsManEnab;
    u32 tevTcEnab;
    u32 perf0;
    u32 perf1;
    u32 perfSel;
    u8 inDispList;
    u8 dlSaveContext;
    u8 abtWaitPECopy;
    u8 dirtyVAT;
    u32 dirtyState;
} GXData;

extern GXData* const __GXData;

/* 1024.0f lives in the shared .sdata2 pool of the GX library. */
extern const f32 lbl_8038AAD8;

void fn_8015A368(u32 tmap, u32 tcoord);

/* ------------------------------------------------------------------ */
/* GXTexture.c                                                          */
/* ------------------------------------------------------------------ */

/* GXSetTexCoordBias */
void fn_8015A304(u32 coord, u8 s_enable, u8 t_enable) {
    SET_REG_FIELD(2058, __GXData->suTs0[coord], 1, 16, s_enable);
    SET_REG_FIELD(2059, __GXData->suTs1[coord], 1, 16, t_enable);

    if (__GXData->tcsManEnab & (1 << coord)) {
        GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
        GX_WRITE_RAS_REG(__GXData->suTs1[coord]);
        __GXData->bpSentNot = 0;
    }
}

#pragma dont_inline on
/* __SetSURegs */
void fn_8015A368(u32 tmap, u32 tcoord) {
    u32 w;
    u32 h;
    u8 s_bias;
    u8 t_bias;

    w = GET_REG_FIELD(__GXData->tImage0[tmap], 10, 0);
    h = GET_REG_FIELD(__GXData->tImage0[tmap], 10, 10);
    SET_REG_FIELD(2089, __GXData->suTs0[tcoord], 16, 0, w);
    SET_REG_FIELD(2090, __GXData->suTs1[tcoord], 16, 0, h);
    s_bias = GET_REG_FIELD(__GXData->tMode0[tmap], 2, 0) == 1;
    t_bias = GET_REG_FIELD(__GXData->tMode0[tmap], 2, 2) == 1;
    SET_REG_FIELD(2096, __GXData->suTs0[tcoord], 1, 16, s_bias);
    SET_REG_FIELD(2097, __GXData->suTs1[tcoord], 1, 16, t_bias);
    GX_WRITE_RAS_REG(__GXData->suTs0[tcoord]);
    GX_WRITE_RAS_REG(__GXData->suTs1[tcoord]);
    __GXData->bpSentNot = 0;
}
#pragma dont_inline off

/* __GXSetSUTexRegs */
void fn_8015A408(void) {
    u32 nStages;
    u32 nIndStages;
    u32 i;
    u32 map;
    u32 tmap;
    u32 coord;
    u32* ptref;

    if (__GXData->tcsManEnab != 0xFF) {
        nStages = GET_REG_FIELD(__GXData->genMode, 4, 10) + 1;
        nIndStages = GET_REG_FIELD(__GXData->genMode, 3, 16);
        for (i = 0; i < nIndStages; i++) {
            switch (i) {
            case 0:
                tmap = GET_REG_FIELD(__GXData->iref, 3, 0);
                coord = GET_REG_FIELD(__GXData->iref, 3, 3);
                break;
            case 1:
                tmap = GET_REG_FIELD(__GXData->iref, 3, 6);
                coord = GET_REG_FIELD(__GXData->iref, 3, 9);
                break;
            case 2:
                tmap = GET_REG_FIELD(__GXData->iref, 3, 12);
                coord = GET_REG_FIELD(__GXData->iref, 3, 15);
                break;
            case 3:
                tmap = GET_REG_FIELD(__GXData->iref, 3, 18);
                coord = GET_REG_FIELD(__GXData->iref, 3, 21);
                break;
            }
            if (!(__GXData->tcsManEnab & (1 << coord))) {
                fn_8015A368(tmap, coord);
            }
        }

        i = 0;
        for (i = 0; i < nStages; i++) {
            ptref = &__GXData->tref[i / 2];
            map = __GXData->texmapId[i];
            tmap = map & 0xFFFFFEFF;
            if (i & 1) {
                coord = GET_REG_FIELD(*ptref, 3, 15);
            } else {
                coord = GET_REG_FIELD(*ptref, 3, 3);
            }
            if ((tmap != 0xFF) && !(__GXData->tcsManEnab & (1 << coord)) && (__GXData->tevTcEnab & (1 << i))) {
                fn_8015A368(tmap, coord);
            }
        }
    }
}

/* __GXSetTmemConfig */
void __GXSetTmemConfig(u32 config) {
    switch (config) {
    case 2:
        GX_WRITE_RAS_REG(0x8c0d8000);
        GX_WRITE_RAS_REG(0x900dc000);

        GX_WRITE_RAS_REG(0x8d0d8800);
        GX_WRITE_RAS_REG(0x910dc800);

        GX_WRITE_RAS_REG(0x8e0d9000);
        GX_WRITE_RAS_REG(0x920dd000);

        GX_WRITE_RAS_REG(0x8f0d9800);
        GX_WRITE_RAS_REG(0x930dd800);

        GX_WRITE_RAS_REG(0xac0da000);
        GX_WRITE_RAS_REG(0xb00dc400);

        GX_WRITE_RAS_REG(0xad0da800);
        GX_WRITE_RAS_REG(0xb10dcc00);

        GX_WRITE_RAS_REG(0xae0db000);
        GX_WRITE_RAS_REG(0xb20dd400);

        GX_WRITE_RAS_REG(0xaf0db800);
        GX_WRITE_RAS_REG(0xb30ddc00);
        break;
    case 1:
        GX_WRITE_RAS_REG(0x8c0d8000);
        GX_WRITE_RAS_REG(0x900dc000);

        GX_WRITE_RAS_REG(0x8d0d8800);
        GX_WRITE_RAS_REG(0x910dc800);

        GX_WRITE_RAS_REG(0x8e0d9000);
        GX_WRITE_RAS_REG(0x920dd000);

        GX_WRITE_RAS_REG(0x8f0d9800);
        GX_WRITE_RAS_REG(0x930dd800);

        GX_WRITE_RAS_REG(0xac0da000);
        GX_WRITE_RAS_REG(0xb00de000);

        GX_WRITE_RAS_REG(0xad0da800);
        GX_WRITE_RAS_REG(0xb10de800);

        GX_WRITE_RAS_REG(0xae0db000);
        GX_WRITE_RAS_REG(0xb20df000);

        GX_WRITE_RAS_REG(0xaf0db800);
        GX_WRITE_RAS_REG(0xb30df800);

        break;
    case 0:
    default:
        GX_WRITE_RAS_REG(0x8c0d8000);
        GX_WRITE_RAS_REG(0x900dc000);

        GX_WRITE_RAS_REG(0x8d0d8400);
        GX_WRITE_RAS_REG(0x910dc400);

        GX_WRITE_RAS_REG(0x8e0d8800);
        GX_WRITE_RAS_REG(0x920dc800);

        GX_WRITE_RAS_REG(0x8f0d8c00);
        GX_WRITE_RAS_REG(0x930dcc00);

        GX_WRITE_RAS_REG(0xac0d9000);
        GX_WRITE_RAS_REG(0xb00dd000);

        GX_WRITE_RAS_REG(0xad0d9400);
        GX_WRITE_RAS_REG(0xb10dd400);

        GX_WRITE_RAS_REG(0xae0d9800);
        GX_WRITE_RAS_REG(0xb20dd800);

        GX_WRITE_RAS_REG(0xaf0d9c00);
        GX_WRITE_RAS_REG(0xb30ddc00);

        break;
    }
}

/* ------------------------------------------------------------------ */
/* GXBump.c                                                             */
/* ------------------------------------------------------------------ */

