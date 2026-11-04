/* GDSetVtxAttrFmtv */
#include <dolphin/gx/GXCommandList.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
/* no GDBase.h: its checked write helpers conflict with the direct path */
#include <dolphin/gd/GDFile.h>
#include <dolphin/gd/GDGeometry.h>
#include <dolphin/gd/GDIndirect.h>
#include <dolphin/gd/GDLight.h>
#include <dolphin/gd/GDPixel.h>
#include <dolphin/gd/GDTev.h>
#include <dolphin/gd/GDTexture.h>
#include <dolphin/gd/GDTransform.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>

typedef struct {
    u8 unk0[8];
    u8* ptr;
} GDWriteByte;

typedef struct {
    u8 unk0[8];
    u32* ptr;
} GDWriteWord;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16* ptr;
} GDWriteHalf;

extern GDWriteByte* lbl_80386AF0;

static inline void GDWrite_u8(u8 data) {
    *lbl_80386AF0->ptr++ = data;
}

static inline void GDWrite_u16(u16 data) {
    *((GDWriteHalf*)lbl_80386AF0)->ptr++ = data;
}

static inline void GDWrite_u24(u32 data) {
    GDWrite_u8((u8)((data >> 16) & 0xFF));
    GDWrite_u8((u8)((data >> 8) & 0xFF));
    GDWrite_u8((u8)((data >> 0) & 0xFF));
}

static inline void GDWrite_u32(u32 data) {
    *((GDWriteWord*)lbl_80386AF0)->ptr++ = data;
}

static inline void GDWrite_f32(f32 data) {
    union {
        f32 f;
        u32 u;
    } fid;
    fid.f = data;
    GDWrite_u32(fid.u);
}

static inline void GDWriteBPCmd(u32 regval) {
    GDWrite_u8(GX_LOAD_BP_REG);
    GDWrite_u32(regval);
}

static inline void GDWriteCPCmd(u8 addr, u32 val) {
    GDWrite_u8(GX_LOAD_CP_REG);
    GDWrite_u8(addr);
    GDWrite_u32(val);
}

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(GX_LOAD_XF_REG);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

static inline void GDWriteXFCmd(u16 addr, u32 val) {
    GDWrite_u8(GX_LOAD_XF_REG);
    GDWrite_u16(0);
    GDWrite_u16(addr);
    GDWrite_u32(val);
}

#define GDSetVtxAttrFmtv fn_80181D70
void GDSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList* list) {
    u32 posCnt = GX_POS_XYZ;
    u32 posType = GX_F32;
    u32 posFrac = 0;

    u32 nrmCnt = GX_NRM_XYZ;
    u32 nrmType = GX_F32;
    u32 nrmIdx3 = 0;

    u32 c0Cnt = GX_CLR_RGBA;
    u32 c0Type = GX_RGBA8;

    u32 c1Cnt = GX_CLR_RGBA;
    u32 c1Type = GX_RGBA8;

    u32 tx0Cnt = GX_TEX_ST;
    u32 tx0Type = GX_F32;
    u32 tx0Frac = 0;

    u32 tx1Cnt = GX_TEX_ST;
    u32 tx1Type = GX_F32;
    u32 tx1Frac = 0;

    u32 tx2Cnt = GX_TEX_ST;
    u32 tx2Type = GX_F32;
    u32 tx2Frac = 0;

    u32 tx3Cnt = GX_TEX_ST;
    u32 tx3Type = GX_F32;
    u32 tx3Frac = 0;

    u32 tx4Cnt = GX_TEX_ST;
    u32 tx4Type = GX_F32;
    u32 tx4Frac = 0;

    u32 tx5Cnt = GX_TEX_ST;
    u32 tx5Type = GX_F32;
    u32 tx5Frac = 0;

    u32 tx6Cnt = GX_TEX_ST;
    u32 tx6Type = GX_F32;
    u32 tx6Frac = 0;

    u32 tx7Cnt = GX_TEX_ST;
    u32 tx7Type = GX_F32;
    u32 tx7Frac = 0;

    ASSERTMSGLINE(221, vtxfmt < GX_MAX_VTXFMT, "GDSetVtxAttrFmtv: invalid vtx fmt");

    for (; list->attr != GX_VA_NULL; ++list) {
        ASSERTMSGLINE(226, list->attr >= GX_VA_POS && list->attr <= GX_VA_TEX7, "GDSetVtxAttrFmtv: invalid attribute");
        ASSERTMSGLINE(227, list->frac < 32, "GDSetVtxAttrFmtv: invalid frac value");

        switch (list->attr) {
        case GX_VA_POS:
            posCnt = list->cnt;
            posType = list->type;
            posFrac = list->frac;
            break;
        case GX_VA_NRM:
        case GX_VA_NBT:
            nrmType = list->type;
            if (list->cnt == GX_NRM_NBT3) {
                nrmCnt = GX_NRM_NBT;
                nrmIdx3 = 1;
            } else {
                nrmCnt = list->cnt;
                nrmIdx3 = 0;
            }
            break;
        case GX_VA_CLR0:
            c0Cnt = list->cnt;
            c0Type = list->type;
            break;
        case GX_VA_CLR1:
            c1Cnt = list->cnt;
            c1Type = list->type;
            break;
        case GX_VA_TEX0:
            tx0Cnt = list->cnt;
            tx0Type = list->type;
            tx0Frac = list->frac;
            break;
        case GX_VA_TEX1:
            tx1Cnt = list->cnt;
            tx1Type = list->type;
            tx1Frac = list->frac;
            break;
        case GX_VA_TEX2:
            tx2Cnt = list->cnt;
            tx2Type = list->type;
            tx2Frac = list->frac;
            break;
        case GX_VA_TEX3:
            tx3Cnt = list->cnt;
            tx3Type = list->type;
            tx3Frac = list->frac;
            break;
        case GX_VA_TEX4:
            tx4Cnt = list->cnt;
            tx4Type = list->type;
            tx4Frac = list->frac;
            break;
        case GX_VA_TEX5:
            tx5Cnt = list->cnt;
            tx5Type = list->type;
            tx5Frac = list->frac;
            break;
        case GX_VA_TEX6:
            tx6Cnt = list->cnt;
            tx6Type = list->type;
            tx6Frac = list->frac;
            break;
        case GX_VA_TEX7:
            tx7Cnt = list->cnt;
            tx7Type = list->type;
            tx7Frac = list->frac;
        }
    }

    GDWriteCPCmd(vtxfmt + CP_REG_VAT_GRP0_ID, CP_REG_VAT_GRP0(posCnt, posType, posFrac, nrmCnt, nrmType, c0Cnt, c0Type, c1Cnt, c1Type, tx0Cnt, tx0Type, tx0Frac, 1, nrmIdx3));
    GDWriteCPCmd(vtxfmt + CP_REG_VAT_GRP1_ID, CP_REG_VAT_GRP1(tx1Cnt, tx1Type, tx1Frac, tx2Cnt, tx2Type, tx2Frac, tx3Cnt, tx3Type, tx3Frac, tx4Cnt, tx4Type, 1));
    GDWriteCPCmd(vtxfmt + CP_REG_VAT_GRP2_ID, CP_REG_VAT_GRP2(tx4Frac, tx5Cnt, tx5Type, tx5Frac, tx6Cnt, tx6Type, tx6Frac, tx7Cnt, tx7Type, tx7Frac));
}
