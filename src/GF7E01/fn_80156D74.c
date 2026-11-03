/*
 * GXSetVtxDesc        retail 0x80156D74..0x80156FE0 (0x26C)
 * src/sdk/gx/GXAttr.c
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

static inline void SETVCDATTR(GXAttr Attr, GXAttrType Type) {
    switch (Attr) {
    case GX_VA_PNMTXIDX:   SET_REG_FIELD(212, __GXData->vcdLo, 1, 0, Type); break;
    case GX_VA_TEX0MTXIDX: SET_REG_FIELD(213, __GXData->vcdLo, 1, 1, Type); break;
    case GX_VA_TEX1MTXIDX: SET_REG_FIELD(214, __GXData->vcdLo, 1, 2, Type); break;
    case GX_VA_TEX2MTXIDX: SET_REG_FIELD(215, __GXData->vcdLo, 1, 3, Type); break;
    case GX_VA_TEX3MTXIDX: SET_REG_FIELD(216, __GXData->vcdLo, 1, 4, Type); break;
    case GX_VA_TEX4MTXIDX: SET_REG_FIELD(217, __GXData->vcdLo, 1, 5, Type); break;
    case GX_VA_TEX5MTXIDX: SET_REG_FIELD(218, __GXData->vcdLo, 1, 6, Type); break;
    case GX_VA_TEX6MTXIDX: SET_REG_FIELD(219, __GXData->vcdLo, 1, 7, Type); break;
    case GX_VA_TEX7MTXIDX: SET_REG_FIELD(220, __GXData->vcdLo, 1, 8, Type); break;
    case GX_VA_POS:        SET_REG_FIELD(221, __GXData->vcdLo, 2, 9, Type); break;
    case GX_VA_NRM:
        if (Type != GX_NONE) {
            __GXData->hasNrms = 1;
            __GXData->hasBiNrms = 0;
            __GXData->nrmType = Type;
        } else {
            __GXData->hasNrms = 0;
        }
        break;
    case GX_VA_NBT:
        if (Type != GX_NONE) {
            __GXData->hasBiNrms = 1;
            __GXData->hasNrms = 0;
            __GXData->nrmType = Type;
        } else {
            __GXData->hasBiNrms = 0;
        }
        break;
    case GX_VA_CLR0: SET_REG_FIELD(246, __GXData->vcdLo, 2, 13, Type); break;
    case GX_VA_CLR1: SET_REG_FIELD(247, __GXData->vcdLo, 2, 15, Type); break;
    case GX_VA_TEX0: SET_REG_FIELD(248, __GXData->vcdHi, 2, 0, Type); break;
    case GX_VA_TEX1: SET_REG_FIELD(249, __GXData->vcdHi, 2, 2, Type); break;
    case GX_VA_TEX2: SET_REG_FIELD(250, __GXData->vcdHi, 2, 4, Type); break;
    case GX_VA_TEX3: SET_REG_FIELD(251, __GXData->vcdHi, 2, 6, Type); break;
    case GX_VA_TEX4: SET_REG_FIELD(252, __GXData->vcdHi, 2, 8, Type); break;
    case GX_VA_TEX5: SET_REG_FIELD(253, __GXData->vcdHi, 2, 10, Type); break;
    case GX_VA_TEX6: SET_REG_FIELD(254, __GXData->vcdHi, 2, 12, Type); break;
    case GX_VA_TEX7: SET_REG_FIELD(255, __GXData->vcdHi, 2, 14, Type); break;
    }
}

void fn_80156D74(GXAttr attr, GXAttrType type) {
    SETVCDATTR(attr, type);
    if (__GXData->hasNrms || __GXData->hasBiNrms) {
        SET_REG_FIELD(280, __GXData->vcdLo, 2, 11, __GXData->nrmType);
    } else {
        SET_REG_FIELD(0, __GXData->vcdLo, 2, 11, 0);
    }
    __GXData->dirtyState |= 8;
}

/* tables this split unit owns (jt_tables) */
extern u8 fn_801571F8[];
u8* jumptable_8026A268[17] = { (u8*) fn_801571F8 + 0x3C, (u8*) fn_801571F8 + 0x64, (u8*) fn_801571F8 + 0xB8, (u8*) fn_801571F8 + 0xD4, (u8*) fn_801571F8 + 0xF0, (u8*) fn_801571F8 + 0x118, (u8*) fn_801571F8 + 0x140, (u8*) fn_801571F8 + 0x168, (u8*) fn_801571F8 + 0x190, (u8*) fn_801571F8 + 0x1B8, (u8*) fn_801571F8 + 0x1E0, (u8*) fn_801571F8 + 0x208, (u8*) fn_801571F8 + 0x22C, (u8*) fn_801571F8 + 0x22C, (u8*) fn_801571F8 + 0x22C, (u8*) fn_801571F8 + 0x22C, (u8*) fn_801571F8 + 0x64 };

extern u8 fn_80157454[];
u8* jumptable_8026A2AC[17] = { (u8*) fn_80157454 + 0x50, (u8*) fn_80157454 + 0x78, (u8*) fn_80157454 + 0xCC, (u8*) fn_80157454 + 0xE8, (u8*) fn_80157454 + 0x104, (u8*) fn_80157454 + 0x12C, (u8*) fn_80157454 + 0x154, (u8*) fn_80157454 + 0x17C, (u8*) fn_80157454 + 0x1A4, (u8*) fn_80157454 + 0x1CC, (u8*) fn_80157454 + 0x1F4, (u8*) fn_80157454 + 0x21C, (u8*) fn_80157454 + 0x240, (u8*) fn_80157454 + 0x240, (u8*) fn_80157454 + 0x240, (u8*) fn_80157454 + 0x240, (u8*) fn_80157454 + 0x78 };

extern u8 fn_801577B0[];
u8* jumptable_8026A2F0[7] = { (u8*) fn_801577B0 + 0x1CC, (u8*) fn_801577B0 + 0x1E0, (u8*) fn_801577B0 + 0x1F4, (u8*) fn_801577B0 + 0x208, (u8*) fn_801577B0 + 0x21C, (u8*) fn_801577B0 + 0x230, (u8*) fn_801577B0 + 0x244 };

extern u8 fn_801577B0[];
u8* jumptable_8026A30C[21] = { (u8*) fn_801577B0 + 0x38, (u8*) fn_801577B0 + 0x44, (u8*) fn_801577B0 + 0x50, (u8*) fn_801577B0 + 0x5C, (u8*) fn_801577B0 + 0x78, (u8*) fn_801577B0 + 0x80, (u8*) fn_801577B0 + 0x88, (u8*) fn_801577B0 + 0x90, (u8*) fn_801577B0 + 0x98, (u8*) fn_801577B0 + 0xA0, (u8*) fn_801577B0 + 0xA8, (u8*) fn_801577B0 + 0xB0, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0xB4, (u8*) fn_801577B0 + 0x68, (u8*) fn_801577B0 + 0x70 };
