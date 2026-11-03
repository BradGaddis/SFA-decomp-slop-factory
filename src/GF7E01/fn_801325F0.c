#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"

static void fn_801325F0(OSFontHeader* font, u8* src, u8* dst) { 
    int i;
    u8* colorIndex = &font->c0;

    if (font->sheetFormat == GX_TF_I4) {
        for (i = (s32)(font->sheetFullSize) / 2 - 1; i >= 0; i--) {
            dst[i * 2 + 0] =
                colorIndex[src[i] >> 6 & 3] & 0xF0 | colorIndex[src[i] >> 4 & 3] & 0x0F;
            dst[i * 2 + 1] =
                colorIndex[src[i] >> 2 & 3] & 0xF0 | colorIndex[src[i] >> 0 & 3] & 0x0F;
        }
    } else if (font->sheetFormat == GX_TF_IA4) {
        for (i = (s32)(font->sheetFullSize) / 4 - 1; i >= 0; i--) {
            dst[i * 4 + 0] = colorIndex[src[i] >> 6 & 3];
            dst[i * 4 + 1] = colorIndex[src[i] >> 4 & 3];
            dst[i * 4 + 2] = colorIndex[src[i] >> 2 & 3];
            dst[i * 4 + 3] = colorIndex[src[i] >> 0 & 3];
        }
    }

    fn_8012F134(dst, font->sheetFullSize);
}
