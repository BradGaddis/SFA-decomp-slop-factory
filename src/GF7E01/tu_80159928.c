/* GXTexture.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x80159928-0x8015A304 (2524 bytes)
 * covers these retail split units, in order:
 *   0x80159928  fn_80159928
 *   0x80159A84  fn_80159A84
 *   0x80159B4C  fn_80159B4C
 *   0x80159D98  fn_80159D98
 *   0x80159EFC  fn_80159EFC
 *   0x80159F04  fn_80159F04
 *   0x80159F1C  fn_80159F1C
 *   0x8015A098  fn_8015A098
 *   0x8015A0EC  GXInitTexCacheRegion
 *   0x8015A1E0  GXInitTlutRegion
 *   0x8015A218  fn_8015A218
 *   0x8015A260  fn_8015A260
 *   0x8015A274  fn_8015A274
 *   0x8015A288  fn_8015A288
 * The object also owns these retail data ranges:
 *   .data 0x8026A560-0x8026A784 (548 bytes)
 *   .sdata2 0x8038AAB0-0x8038AAD8 (40 bytes)
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

extern u8 lbl_803858B8[8];
extern u8 lbl_803858C0[8];
extern u8 lbl_803858C8[8];
extern u8 lbl_803858D0[8];
extern u8 lbl_803858D8[8];
extern u8 lbl_803858E0[8];
extern u8 lbl_803858E8[8];
extern u8 lbl_803858F0[6];
GXTlutRegionCallback fn_8015A274(GXTlutRegionCallback f);
void fn_80159F1C(GXTexObj* obj, GXTexRegion* region, GXTexMapID id);
void fn_80159B4C(GXTexObj* obj, void* image_ptr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, GXBool mipmap);
void fn_80159D98(GXTexObj* obj, GXTexFilter min_filt, GXTexFilter mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, GXAnisotropy max_aniso);
void fn_8015A288(GXTexCoordID coord, GXBool enable, u16 ss, u16 ts);
void fn_8015A218(void);
void fn_80159A84(GXTexFmt fmt, u16 wd, u16 ht, u32* rowTiles, u32* colTiles, u32* cmpTiles);
GXTexFmt fn_80159EFC(const GXTexObj* to);
GXBool fn_80159F04(const GXTexObj* to);
void GXInitTexCacheRegion(GXTexRegion* region, u8 is_32b_mipmap, u32 tmem_even, GXTexCacheSize size_even, u32 tmem_odd, GXTexCacheSize size_odd);
void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size);
static inline void __gxtu___GXGetTexTileShift(GXTexFmt fmt, u32* rowTileS, u32* colTileS);
u32 fn_80159928(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod);
GXTexRegionCallback fn_8015A260(GXTexRegionCallback f);
void fn_8015A098(GXTexObj* obj, GXTexMapID id);


// GXTexObj internal data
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

// GXTexRegion internal data
typedef struct __GXTexRegionInt_struct {
    u32 image1;
    u32 image2;
    u16 sizeEven;
    u16 sizeOdd;
    u8 is32bMipmap;
    u8 isCached;
} __GXTexRegionInt;

// GXTlutObj internal data
typedef struct __GXTlutObjInt_struct {
    u32 tlut;
    u32 loadTlut0;
    u16 numEntries;
} __GXTlutObjInt;

// GXTlutRegion internal data
typedef struct __GXTlutRegionInt_struct {
    u32 loadTlut1;
    __GXTlutObjInt tlutObj;
} __GXTlutRegionInt;











static inline void __gxtu___GXGetTexTileShift(GXTexFmt fmt, u32* rowTileS, u32* colTileS) {
    switch (fmt) {
    case GX_TF_I4:
    case 0x8:
    case GX_TF_CMPR:
    case GX_CTF_R4:
    case GX_CTF_Z4:
        *rowTileS = 3;
        *colTileS = 3;
        break;
    case GX_TF_I8:
    case GX_TF_IA4:
    case 0x9:
    case GX_TF_Z8:
    case GX_CTF_RA4:
    case GX_TF_A8:
    case GX_CTF_R8:
    case GX_CTF_G8:
    case GX_CTF_B8:
    case GX_CTF_Z8M:
    case GX_CTF_Z8L:
        *rowTileS = 3;
        *colTileS = 2;
        break;
    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case GX_TF_RGBA8:
    case 0xA:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case GX_CTF_RA8:
    case GX_CTF_RG8:
    case GX_CTF_GB8:
    case GX_CTF_Z16L:
        *rowTileS = 2;
        *colTileS = 2;
        break;
    default:
        *rowTileS = *colTileS = 0;
        ASSERTMSGLINEV(444, 0, "%s: invalid texture format", "GX");
        break;
    }
}

u32 fn_80159928(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod) {
    u32 tileShiftX;
    u32 tileShiftY;
    u32 tileBytes;
    u32 bufferSize;
    u32 nx;
    u32 ny;
    u32 level;

    ASSERTMSGLINEV(460, width <= 1024, "%s: width too large", "fn_80159928");
    ASSERTMSGLINEV(461, height <= 1024, "%s: height too large", "fn_80159928");

    __gxtu___GXGetTexTileShift(format, &tileShiftX, &tileShiftY);
    if (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) {
        tileBytes = 64;
    } else {
        tileBytes = 32;
    }

    if (mipmap == GX_TRUE) {
        nx = 1 << (31 - __cntlzw(width));
        ASSERTMSGLINEV(479, width == nx, "%s: width must be a power of 2", "fn_80159928");
        ny = 1 << (31 - __cntlzw(height));
        ASSERTMSGLINEV(482, height == ny, "%s: height must be a power of 2", "fn_80159928");

        bufferSize = 0;
        for (level = 0; level < max_lod; level++) {
            nx = (width + (1 << tileShiftX) - 1) >> tileShiftX;
            ny = (height + (1 << tileShiftY) - 1) >> tileShiftY;
            bufferSize += tileBytes * (nx * ny);
            if (width == 1 && height == 1) {
                break;
            }
            width = (width > 1) ? width >> 1 : 1;
            height = (height > 1) ? height >> 1 : 1;
        }
    } else {
        nx = (width + (1 << tileShiftX) - 1) >> tileShiftX;
        ny = (height + (1 << tileShiftY) - 1) >> tileShiftY;
        bufferSize = nx * ny * tileBytes;
    }

    return bufferSize;
}

void fn_80159A84(GXTexFmt fmt, u16 wd, u16 ht, u32* rowTiles, u32* colTiles, u32* cmpTiles) {
    u32 texRowShift;
    u32 texColShift;

    __gxtu___GXGetTexTileShift(fmt, &texRowShift, &texColShift);
    if (wd == 0) {
        wd = 1;
    }
    if (ht == 0) {
        ht = 1;
    }
    *rowTiles = (wd + (1 << texRowShift) - 1) >> texRowShift;
    *colTiles = (ht + (1 << texColShift) - 1) >> texColShift;
    *cmpTiles = (fmt == GX_TF_RGBA8 || fmt == GX_TF_Z24X8) ? 2 : 1;
}

#define SOME_SET_REG_MACRO(reg, size, shift, val)                                                   \
	do {                                                                                            \
		(reg) = (u32)__rlwimi((u32)(reg), (val), (shift), (32 - (shift) - (size)), (31 - (shift))); \
	} while (0);

void fn_80159B4C(GXTexObj* obj, void* image_ptr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, GXBool mipmap) {
    u32 imageBase;
    u32 maxLOD;
    u16 rowT;
    u16 colT;
    u32 rowC;
    u32 colC;
    __GXTexObjInt* t = (__GXTexObjInt*)obj;

    ASSERTMSGLINE(565, obj, "Texture Object Pointer is null");
    CHECK_GXBEGIN(567, "fn_80159B4C");
    ASSERTMSGLINEV(568, width <= 1024, "%s: width too large", "fn_80159B4C");
    ASSERTMSGLINEV(569, height <= 1024, "%s: height too large", "fn_80159B4C");
    ASSERTMSGLINEV(571, !(format & _GX_TF_CTF), "%s: invalid texture format", "fn_80159B4C");

#if DEBUG
    if (wrap_s != GX_CLAMP || mipmap) {
        u32 mask = 1 << (31 - __cntlzw(width));
        ASSERTMSGLINEV(581, width == mask, "%s: width must be a power of 2", "fn_80159B4C");
    }
    if (wrap_t != GX_CLAMP || mipmap) {
        u32 mask = 1 << (31 - __cntlzw(height));
        ASSERTMSGLINEV(586, height == mask, "%s: height must be a power of 2", "fn_80159B4C");
    }
#endif

    memset(t, 0, 0x20);
    SET_REG_FIELD(600, t->mode0, 2, 0, wrap_s);
    SET_REG_FIELD(601, t->mode0, 2, 2, wrap_t);
    SET_REG_FIELD(602, t->mode0, 1, 4, 1);

    if (mipmap) {
        u8 lmax;
        t->flags |= 1;

        if (format == 8 || format == 9 || format == 10) {
            SOME_SET_REG_MACRO(t->mode0, 3, 5, 5);
        } else {
            SOME_SET_REG_MACRO(t->mode0, 3, 5, 6);
        }


        if (width > height) {
            maxLOD = 31 - __cntlzw(width);
        } else {
            maxLOD = 31 - __cntlzw(height);
        }
    
        lmax = 16.0f * maxLOD;
        SET_REG_FIELD(632, t->mode1, 8, 8, lmax);
    } else {
        SOME_SET_REG_MACRO(t->mode0, 3, 5, 4);
    }

    t->fmt = format;
    SET_REG_FIELD(646, t->image0, 10, 0, width - 1);
    SET_REG_FIELD(647, t->image0, 10, 10, height - 1);
    SET_REG_FIELD(648, t->image0, 4, 20, format & 0xF);
    ASSERTMSGLINEV(654, ((u32)image_ptr & 0x1F) == 0, "%s: %s pointer not aligned to 32B", "fn_80159B4C", "image");
    imageBase = (u32)((u32)image_ptr >> 5) & 0x01FFFFFF;
    SET_REG_FIELD(656, t->image3, 21, 0, imageBase);

    switch (format & 0xF) {
    case GX_TF_I4:
    case 8:
        t->loadFmt = 1;
        rowT = 3;
        colT = 3;
        break;
    case GX_TF_I8:
    case GX_TF_IA4:
    case 9:
        t->loadFmt = 2;
        rowT = 3;
        colT = 2;
        break;
    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case 10:
        t->loadFmt = 2;
        rowT = 2;
        colT = 2;
        break;
    case GX_TF_RGBA8:
        t->loadFmt = 3;
        rowT = 2;
        colT = 2;
        break;
    case GX_TF_CMPR:
        t->loadFmt = 0;
        rowT = 3;
        colT = 3;
        break;
    default:
        ASSERTMSGLINEV(699, 0, "%s: invalid texture format", "GXPreLoadEntireTexture");
        t->loadFmt = 2;
        rowT = 2;
        colT = 2;
        break;
    }

    rowC = (width + (1 << rowT) - 1) >> rowT;
    colC = (height + (1 << colT) - 1) >> colT;
    t->loadCnt = (rowC * colC) & 0x7FFF;
    t->flags |= 2;
}



void fn_80159D98(GXTexObj* obj, GXTexFilter min_filt, GXTexFilter mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, GXAnisotropy max_aniso) {
    u8 lbias;
    u8 lmin;
    u8 lmax;
    __GXTexObjInt* t = (__GXTexObjInt*)obj;

    ASSERTMSGLINE(776, obj, "Texture Object Pointer is null");
    CHECK_GXBEGIN(778, "fn_80159D98");

    if (lod_bias < -4.0f) {
        lod_bias = -4.0f;
    } else if (lod_bias >= 4.0f) {
        lod_bias = 3.99f;
    }

    lbias = 32.0f * lod_bias;
    SET_REG_FIELD(788, t->mode0, 8, 9, lbias);
    ASSERTMSG1LINE(791, (u32)mag_filt <= 1, "%s: invalid mag_filt value", "fn_80159D98");
    SET_REG_FIELD(792, t->mode0, 1, 4, (mag_filt == GX_LINEAR) ? 1 : 0);
    ASSERTMSG1LINE(795, (u32)min_filt <= 5, "%s: invalid min_filt value", "fn_80159D98");
    SET_REG_FIELD(796, t->mode0, 3, 5, lbl_803858F0[min_filt]);
    SET_REG_FIELD(798, t->mode0, 1, 8, do_edge_lod ? 0 : 1);
    SET_REG_FIELD(801, t->mode0, 1, 17, 0);
    SET_REG_FIELD(801, t->mode0, 1, 18, 0);
    SET_REG_FIELD(801, t->mode0, 2, 19, max_aniso);
    SET_REG_FIELD(802, t->mode0, 1, 21, bias_clamp);

    if (min_lod < 0.0f) {
        min_lod = 0.0f;
    } else if (min_lod > 10.0f) {
        min_lod = 10.0f;
    }
    lmin = 16.0f * min_lod;
    if (max_lod < 0.0f) {
        max_lod = 0.0f;
    } else if (max_lod > 10.0f) {
        max_lod = 10.0f;
    }
    lmax = 16.0f * max_lod;
    SET_REG_FIELD(816, t->mode1, 8, 0, lmin);
    SET_REG_FIELD(817, t->mode1, 8, 8, lmax);
}

































GXTexFmt fn_80159EFC(const GXTexObj* to) {
    const __GXTexObjInt* t = (const __GXTexObjInt *)to;

    ASSERTMSGLINE(1126, to, "Texture Object Pointer is null");
    return t->fmt;
}





GXBool fn_80159F04(const GXTexObj* to) {
    const __GXTexObjInt* t = (const __GXTexObjInt *)to;

    ASSERTMSGLINE(1144, to, "Texture Object Pointer is null");
    return (t->flags & 1) == 1;
}





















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
    ASSERTMSGLINEV(1260, id < GX_MAX_TEXMAP, "%s: invalid texture map ID", "fn_8015A098");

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
        ASSERTMSGLINEV(1287, __GXData->tlutRegionCallback, "%s: Tex/Tlut Region Callback not set", "fn_8015A098/PreLoaded");
        tlr = (__GXTlutRegionInt*)__GXData->tlutRegionCallback(t->tlutName);
        ASSERTMSGLINEV(1289, tlr, "%s: Tex/Tlut Region Callback returns NULL", "fn_8015A098/PreLoaded");

        SET_REG_FIELD(1291, tlr->tlutObj.tlut, 8, 24, lbl_803858E8[id]);
        GX_WRITE_RAS_REG(tlr->tlutObj.tlut);
    }

    __GXData->tImage0[id] = t->image0;
    __GXData->tMode0[id] = t->mode0;
    __GXData->dirtyState |= 1;
    __GXData->bpSentNot = 0;
}

void fn_8015A098(GXTexObj* obj, GXTexMapID id) {
    GXTexRegion* r;

    CHECK_GXBEGIN(1318, "fn_8015A098");
    ASSERTMSGLINEV(1319, id < 8, "%s: invalid texture map ID", "fn_8015A098");
    ASSERTMSGLINEV(1324, __GXData->texRegionCallback, "%s: Tex/Tlut Region Callback not set", "fn_8015A098");
    r = __GXData->texRegionCallback(obj, id);
    ASSERTMSGLINEV(1326, r, "%s: Tex/Tlut Region Callback returns NULL", "fn_8015A098");
    fn_80159F1C(obj, r, id);
}













void GXInitTexCacheRegion(GXTexRegion* region, u8 is_32b_mipmap, u32 tmem_even, GXTexCacheSize size_even, u32 tmem_odd, GXTexCacheSize size_odd) {
    u32 WidthExp2;
    __GXTexRegionInt* t = (__GXTexRegionInt*)region;

    ASSERTMSGLINE(1484, region, "TexRegion Object Pointer is null");
    CHECK_GXBEGIN(1486, "GXInitTexCacheRegion");
    ASSERTMSGLINEV(1488, (tmem_even & 0x1F) == 0, "%s: %s pointer not aligned to 32B", "GXInitTexCacheRegion", "tmem even");
    ASSERTMSGLINEV(1490, (tmem_odd & 0x1F) == 0, "%s: %s pointer not aligned to 32B", "GXInitTexCacheRegion", "tmem odd");

    switch (size_even) {
    case GX_TEXCACHE_32K:
        WidthExp2 = 3;
        break;
    case GX_TEXCACHE_128K:
        WidthExp2 = 4;
        break;
    case GX_TEXCACHE_512K:
        WidthExp2 = 5;
        break;
    default:
        ASSERTMSGLINEV(1498, 0, "%s: Invalid %s size", "GXInitTexCacheRegion", "tmem even");
        break;
    }

    t->image1 = 0;
    SET_REG_FIELD(1503, t->image1, 15, 0, tmem_even >> 5);
    SET_REG_FIELD(1504, t->image1, 3, 15, WidthExp2);
    SET_REG_FIELD(1505, t->image1, 3, 18, WidthExp2);
    SET_REG_FIELD(1506, t->image1, 1, 21, 0);

    switch (size_odd) {
    case GX_TEXCACHE_32K:
        WidthExp2 = 3;
        break;
    case GX_TEXCACHE_128K:
        WidthExp2 = 4;
        break;
    case GX_TEXCACHE_512K:
        WidthExp2 = 5;
        break;
    case GX_TEXCACHE_NONE:
        WidthExp2 = 0;
        break;
    default:
        ASSERTMSGLINEV(1514, 0, "%s: Invalid %s size", "GXInitTexCacheRegion", "tmem odd");
        break;
    }

    t->image2 = 0;
    SET_REG_FIELD(1519, t->image2, 15, 0, tmem_odd >> 5);
    SET_REG_FIELD(1520, t->image2, 3, 15, WidthExp2);
    SET_REG_FIELD(1521, t->image2, 3, 18, WidthExp2);
    t->is32bMipmap = is_32b_mipmap;
    t->isCached = 1;
}





void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size) {
    __GXTlutRegionInt* t = (__GXTlutRegionInt *)region;

    ASSERTMSGLINE(1652, region, "TLutRegion Object Pointer is null");
    CHECK_GXBEGIN(1654, "GXInitTlutRegion");
    ASSERTMSGLINEV(1655, (tmem_addr & 0x1FF) == 0, "%s: tmem pointer is not aligned to 512B", "GXInitTlutRegion");
    ASSERTMSGLINEV(1656, tlut_size <= 0x400, "%s: tlut size exceeds 16K", "GXInitTlutRegion");
    t->loadTlut1 = 0;
    tmem_addr -= 0x80000;
    SET_REG_FIELD(1660, t->loadTlut1, 10, 0, tmem_addr >> 9);
    SET_REG_FIELD(1661, t->loadTlut1, 11, 10, tlut_size);
    SET_REG_FIELD(1662, t->loadTlut1, 8, 24, 0x65);
}





void fn_8015A218(void) {
    u32 reg0;
    u32 reg1;

    CHECK_GXBEGIN(1755, "fn_8015A218");
    reg0 = 0x66001000;
    reg1 = 0x66001100;
    __GXFlushTextureState();
    GX_WRITE_RAS_REG(reg0);
    GX_WRITE_RAS_REG(reg1);
    __GXFlushTextureState();
}

GXTexRegionCallback fn_8015A260(GXTexRegionCallback f) {
    GXTexRegionCallback oldcb = __GXData->texRegionCallback;

    __GXData->texRegionCallback = f;
    return oldcb;
}

GXTlutRegionCallback fn_8015A274(GXTlutRegionCallback f) {
    GXTlutRegionCallback oldcb = __GXData->tlutRegionCallback;

    __GXData->tlutRegionCallback = f;
    return oldcb;
}



void fn_8015A288(GXTexCoordID coord, GXBool enable, u16 ss, u16 ts) {
    CHECK_GXBEGIN(1989, "fn_8015A288");
    ASSERTMSGLINEV(1991, coord < GX_MAX_TEXCOORD, "%s: bad texcoord specified", "fn_8015A288");
    __GXData->tcsManEnab = (__GXData->tcsManEnab & ~(1 << coord)) | (enable << coord);

    if (enable) {
        SET_REG_FIELD(1997, __GXData->suTs0[coord], 16, 0, (u16)(ss - 1));
        SET_REG_FIELD(1998, __GXData->suTs1[coord], 16, 0, (u16)(ts - 1));
        GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
        GX_WRITE_RAS_REG(__GXData->suTs1[coord]);
        __GXData->bpSentNot = 0;
    }
}












