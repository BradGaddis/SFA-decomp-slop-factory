/* GXGeometry.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x80158358-0x80158678 (800 bytes)
 * covers these retail split units, in order:
 *   0x80158358  fn_80158358
 *   0x801583D8  fn_801583D8
 *   0x801584A8  fn_801584A8
 *   0x80158530  fn_80158530
 *   0x80158570  fn_80158570
 *   0x801585B0  fn_801585B0
 *   0x801585F8  fn_801585F8
 *   0x80158620  fn_80158620
 *   0x80158654  fn_80158654
 */
#define __GXCalculateVLim fn_8015709C
#define __GXSetSUTexRegs fn_8015A408
#define __GXSetVAT fn_801576D4
#define __GXSetVCD fn_80156FE0
#define __GXUpdateBPMask fn_8015AD58

#include <stddef.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

void fn_801583D8(GXPrimitive type, GXVtxFmt vtxfmt, u16 nverts);
void fn_80158530(u8 width, GXTexOffset texOffsets);
void fn_80158620(GXBool enable);
void fn_801584A8(void);
void fn_80158654(void);
void fn_801585B0(GXTexCoordID coord, u8 line_enable, u8 point_enable);
void fn_80158570(u8 pointSize, GXTexOffset texOffsets);
void fn_801585F8(GXCullMode mode);
void fn_80158358(void);


void fn_80158358(void) {
    u32 dState = __GXData->dirtyState;

    if (dState & 1) {
        __GXSetSUTexRegs();
    }
    if (dState & 2) {
        __GXUpdateBPMask();
    }
    if (dState & 4) {
        fn_80158654();
    }
    if (dState & 8) {
        __GXSetVCD();
    }
    if (dState & 0x10) {
        __GXSetVAT();
    }
    if (dState & 0x18) {
        __GXCalculateVLim();
    }

    __GXData->dirtyState = 0;
}

void fn_801583D8(GXPrimitive type, GXVtxFmt vtxfmt, u16 nverts) {
    ASSERTMSGLINE(359, vtxfmt < GX_MAX_VTXFMT,   "fn_801583D8: Format Index is out of range");
    ASSERTMSGLINE(360, !__GXinBegin, "fn_801583D8: called inside another fn_801583D8/GXEnd");

    if (__GXData->dirtyState != 0) {
        fn_80158358();
    }

#if DEBUG
    if (!__GXData->inDispList) {
        __GXVerifyState(vtxfmt);
    }
    __GXinBegin = 1;
#endif

    if (*(u32*)&__GXData->vNumNot == 0) {  // checks both vNum and bpSentNot
        fn_801584A8();
    }
    GX_WRITE_U8(vtxfmt | type);
    GX_WRITE_U16(nverts);
}

void fn_801584A8(void) {
    u32 i;
    u32 numD = __GXData->vNum * __GXData->vLim;

    GX_WRITE_U8(0x98);
    GX_WRITE_U16(__GXData->vNum);
    for (i = 0; i < numD; i += 4) {
        GX_WRITE_U32(0);
    }
    __GXData->bpSentNot = 1;
}

void fn_80158530(u8 width, GXTexOffset texOffsets) {
    CHECK_GXBEGIN(440, "fn_80158530");
    SET_REG_FIELD(441, __GXData->lpSize, 8, 0, width);
    SET_REG_FIELD(442, __GXData->lpSize, 3, 16, texOffsets);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXData->bpSentNot = 0;
}



void fn_80158570(u8 pointSize, GXTexOffset texOffsets) {
    CHECK_GXBEGIN(484, "fn_80158570");
    SET_REG_FIELD(485, __GXData->lpSize, 8, 8, pointSize);
    SET_REG_FIELD(486, __GXData->lpSize, 3, 19, texOffsets);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXData->bpSentNot = 0;
}



void fn_801585B0(GXTexCoordID coord, u8 line_enable, u8 point_enable) {
    CHECK_GXBEGIN(529, "fn_801585B0");

    ASSERTMSGLINE(531, coord < GX_MAX_TEXCOORD, "fn_801585B0: Invalid coordinate Id");

    SET_REG_FIELD(533, __GXData->suTs0[coord], 1, 18, line_enable);
    SET_REG_FIELD(534, __GXData->suTs0[coord], 1, 19, point_enable);
    GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
    __GXData->bpSentNot = 0;
}

void fn_801585F8(GXCullMode mode) {
    GXCullMode hwMode;

    CHECK_GXBEGIN(557, "fn_801585F8");
#if DEBUG
    switch (mode) {
    case GX_CULL_FRONT: hwMode = GX_CULL_BACK;  break;
    case GX_CULL_BACK:  hwMode = GX_CULL_FRONT; break;
    default:            hwMode = mode;          break;
    }
#else
    hwMode = (mode >> 1) & 1;
    __rlwimi(hwMode, mode, 1, 30, 30);
#endif

    SET_REG_FIELD(570, __GXData->genMode, 2, 14, hwMode);
    __GXData->dirtyState |= 4;
}



void fn_80158620(GXBool enable) {
    u32 reg;

    CHECK_GXBEGIN(613, "fn_80158620");

    SET_REG_FIELD(615, __GXData->genMode, 1, 19, enable);
    reg = 0xFE080000;
    GX_WRITE_RAS_REG(reg);
    GX_WRITE_RAS_REG(__GXData->genMode);
}

void fn_80158654(void) {
    GX_WRITE_RAS_REG(__GXData->genMode);
    __GXData->bpSentNot = 0;
}
