#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


typedef struct __GXTlutObjInt_struct {
    u32 tlut;
    u32 loadTlut0;
    u16 numEntries;
} __GXTlutObjInt;

void GXLoadTexObj(GXTexObj* obj, GXTexMapID id);
extern u8 lbl_803858C8[8];
extern u8 lbl_803858D0[8];
extern u8 lbl_803858D8[8];
extern u8 lbl_803858E0[8];
extern u8 lbl_803858B8[8];
extern u8 lbl_803858C0[8];
extern u8 lbl_803858E8[8];
typedef struct __GXTexObjInt_struct {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    void* userData;
    GXTexFmt fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
} __GXTexObjInt;
typedef struct __GXTexRegionInt_struct {
    u32 image1;
    u32 image2;
    u16 sizeEven;
    u16 sizeOdd;
    u8 is32bMipmap;
    u8 isCached;
} __GXTexRegionInt;
typedef struct __GXTlutRegionInt_struct {
    u32 loadTlut1;
    __GXTlutObjInt tlutObj;
} __GXTlutRegionInt;

void fn_80159F1C(GXTexObj* obj, GXTexRegion* region, GXTexMapID id) {
    __GXTlutRegionInt* tlr;
    u32 m0;
    u32 m1;
    u32 img0;
    u32 img1;
    u32 img2;
    u32 img3;
    __GXTexObjInt* t = (__GXTexObjInt*)obj;
    __GXTexRegionInt* r = (__GXTexRegionInt *)region;

    ASSERTMSGLINE(1257, obj, "Texture Object Pointer is null");
    ASSERTMSGLINE(1257, region, "TexRegion Object Pointer is null");
    CHECK_GXBEGIN(1259, "fn_80159F1C");
    ASSERTMSGLINEV(1260, id < GX_MAX_TEXMAP, "%s: invalid texture map ID", "GXLoadTexObj");

    m0 = t->mode0;
    m1 = t->mode1;
    img0 = t->image0;
    img1 = r->image1;
    img2 = r->image2;
    img3 = t->image3;

    SET_REG_FIELD(1271, t->mode0, 8, 24, lbl_803858B8[id]);
    SET_REG_FIELD(1272, t->mode1, 8, 24, lbl_803858C0[id]);
    SET_REG_FIELD(1273, t->image0, 8, 24, lbl_803858C8[id]);
    SET_REG_FIELD(1274, r->image1, 8, 24, lbl_803858D0[id]);
    SET_REG_FIELD(1275, r->image2, 8, 24, lbl_803858D8[id]);
    SET_REG_FIELD(1276, t->image3, 8, 24, lbl_803858E0[id]);

    GX_WRITE_RAS_REG(t->mode0);
    GX_WRITE_RAS_REG(t->mode1);
    GX_WRITE_RAS_REG(t->image0);
    GX_WRITE_RAS_REG(r->image1);
    GX_WRITE_RAS_REG(r->image2);
    GX_WRITE_RAS_REG(t->image3);

    if (!(t->flags & 2)) {
        ASSERTMSGLINEV(1287, __GXData->tlutRegionCallback, "%s: Tex/Tlut Region Callback not set", "GXLoadTexObj/PreLoaded");
        tlr = (__GXTlutRegionInt*)__GXData->tlutRegionCallback(t->tlutName);
        ASSERTMSGLINEV(1289, tlr, "%s: Tex/Tlut Region Callback returns NULL", "GXLoadTexObj/PreLoaded");

        SET_REG_FIELD(1291, tlr->tlutObj.tlut, 8, 24, lbl_803858E8[id]);
        GX_WRITE_RAS_REG(tlr->tlutObj.tlut);
    }

    __GXData->tImage0[id] = t->image0;
    __GXData->tMode0[id] = t->mode0;
    __GXData->dirtyState |= 1;
    __GXData->bpSentNot = 0;
}
