/*
 * GXSetVtxAttrFmtv    retail 0x80157454..0x801576D4 (0x280)
 * src/sdk/gx/GXAttr.c
 *
 * The unit's jump table (17 entries, 0x8026A2AC..0x8026A2F0) sits between the
 * tables of GXSetVtxAttrFmt and GXSetTexCoordGen2 in .data but is not claimed
 * by any unit in config/GF7E01/splits.txt, so this object necessarily carries
 * an extra .data section.  Text and relocation kinds are exact.
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

static inline void SETVAT(u32* va, u32* vb, u32* vc, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 shft) {
    switch (attr) {
    case GX_VA_POS:
        SET_REG_FIELD(583, *va, 1, 0, cnt);
        SET_REG_FIELD(584, *va, 3, 1, type);
        SET_REG_FIELD(585, *va, 5, 4, shft);
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        SET_REG_FIELD(593, *va, 3, 10, type);
        if (cnt == GX_NRM_NBT3) {
            SET_REG_FIELD(0, *va, 1, 9, 1);
            SET_REG_FIELD(0, *va, 1, 31, 1);
        } else {
            SET_REG_FIELD(599, *va, 1, 9, cnt);
            SET_REG_FIELD(599, *va, 1, 31, 0);
        }
        break;
    case GX_VA_CLR0:
        SET_REG_FIELD(605, *va, 1, 13, cnt);
        SET_REG_FIELD(606, *va, 3, 14, type);
        break;
    case GX_VA_CLR1:
        SET_REG_FIELD(609, *va, 1, 0x11, cnt);
        SET_REG_FIELD(610, *va, 3, 18, type);
        break;
    case GX_VA_TEX0:
        SET_REG_FIELD(613, *va, 1, 0x15, cnt);
        SET_REG_FIELD(614, *va, 3, 0x16, type);
        SET_REG_FIELD(615, *va, 5, 0x19, shft);
        break;
    case GX_VA_TEX1:
        SET_REG_FIELD(618, *vb, 1, 0, cnt);
        SET_REG_FIELD(619, *vb, 3, 1, type);
        SET_REG_FIELD(620, *vb, 5, 4, shft);
        break;
    case GX_VA_TEX2:
        SET_REG_FIELD(623, *vb, 1, 9, cnt);
        SET_REG_FIELD(624, *vb, 3, 10, type);
        SET_REG_FIELD(625, *vb, 5, 13, shft);
        break;
    case GX_VA_TEX3:
        SET_REG_FIELD(628, *vb, 1, 18, cnt);
        SET_REG_FIELD(629, *vb, 3, 19, type);
        SET_REG_FIELD(630, *vb, 5, 22, shft);
        break;
    case GX_VA_TEX4:
        SET_REG_FIELD(633, *vb, 1, 27, cnt);
        SET_REG_FIELD(634, *vb, 3, 28, type);
        SET_REG_FIELD(635, *vc, 5, 0, shft);
        break;
    case GX_VA_TEX5:
        SET_REG_FIELD(638, *vc, 1, 5, cnt);
        SET_REG_FIELD(639, *vc, 3, 6, type);
        SET_REG_FIELD(640, *vc, 5, 9, shft);
        break;
    case GX_VA_TEX6:
        SET_REG_FIELD(643, *vc, 1, 14, cnt);
        SET_REG_FIELD(644, *vc, 3, 15, type);
        SET_REG_FIELD(645, *vc, 5, 18, shft);
        break;
    case GX_VA_TEX7:
        SET_REG_FIELD(648, *vc, 1, 23, cnt);
        SET_REG_FIELD(649, *vc, 3, 24, type);
        SET_REG_FIELD(650, *vc, 5, 27, shft);
        break;
    }
}

void fn_80157454(GXVtxFmt vtxfmt, const GXVtxAttrFmtList* list) {
    u32* va;
    u32* vb;
    u32* vc;

    va = &__GXData->vatA[vtxfmt];
    vb = &__GXData->vatB[vtxfmt];
    vc = &__GXData->vatC[vtxfmt];

    while (list->attr != GX_VA_NULL) {
        SETVAT(va, vb, vc, list->attr, list->cnt, list->type, list->frac);
        list++;
    }
    __GXData->dirtyState |= 0x10;
    __GXData->dirtyVAT |= (u8)(1 << (u8)vtxfmt);
}
