#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void __GXGetTexTileShift(GXTexFmt fmt, u32* rowTileS, u32* colTileS);

static inline void __GXGetTexTileShift(GXTexFmt fmt, u32* rowTileS, u32* colTileS);

static inline void __GXGetTexTileShift(GXTexFmt fmt, u32* rowTileS, u32* colTileS) {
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

    __GXGetTexTileShift(format, &tileShiftX, &tileShiftY);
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

extern u8 fn_80159A84[];
u8* jumptable_8026A654[61] = { (u8*) fn_80159A84 + 0x20, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x20, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x20, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x20, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x38, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x20, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x2C, (u8*) fn_80159A84 + 0x44, (u8*) fn_80159A84 + 0x38 };

extern u8 fn_80159B4C[];
u8* jumptable_8026A748[15] = { (u8*) fn_80159B4C + 0x180, (u8*) fn_80159B4C + 0x194, (u8*) fn_80159B4C + 0x194, (u8*) fn_80159B4C + 0x1A8, (u8*) fn_80159B4C + 0x1A8, (u8*) fn_80159B4C + 0x1A8, (u8*) fn_80159B4C + 0x1BC, (u8*) fn_80159B4C + 0x1E4, (u8*) fn_80159B4C + 0x180, (u8*) fn_80159B4C + 0x194, (u8*) fn_80159B4C + 0x1A8, (u8*) fn_80159B4C + 0x1E4, (u8*) fn_80159B4C + 0x1E4, (u8*) fn_80159B4C + 0x1E4, (u8*) fn_80159B4C + 0x1D0 };

/* .sdata2 literals owned by this split unit (neighbours share the range) */
const f32 lbl_8038AAB0 = 16.0f;
const f64 lbl_8038AAB8 = 4503599627370496.0;
const f32 lbl_8038AAC0 = -4.0f;
const f32 lbl_8038AAC4 = 4.0f;
const f32 lbl_8038AAC8 = 3.99f;
const f32 lbl_8038AACC = 32.0f;
const f32 lbl_8038AAD0 = 0.0f;
const f32 lbl_8038AAD4 = 10.0f;
