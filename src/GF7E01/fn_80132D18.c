/* OSFont.c: shipped SDK source, reproduced as the retail object fn_80132D18.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk. Retail inlined the same file's OSGetFontEncode
 * into it, so the callee appears here as a static inline; its file-statics live
 * in the split's data units and are named through the #defines below.
 */

#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"

typedef char* (*ParseStringCallback)(u16, char*, OSFontHeader**, int*);

extern ParseStringCallback lbl_803864E8;
#define ParseString lbl_803864E8

extern u16 lbl_803857B8;
#define FontEncode lbl_803857B8

extern char* fn_80132214(u16 encode, const char* string, OSFontHeader** pfont,
                          int* pfontCode);
#define ParseStringS fn_80132214

static inline u16 inlineGetFontEncode(void) {
    if (FontEncode != 0xFFFF) {
        return FontEncode;
    }

    switch (*(int*)OSPhysicalToCached(0xCC)) {
    case VI_NTSC:
        FontEncode = (__VIRegs[VI_DTV_STAT] & 2) ? OS_FONT_ENCODE_SJIS : OS_FONT_ENCODE_ANSI;
        break;
    case VI_PAL:
    case VI_MPAL:
    case VI_DEBUG:
    case VI_DEBUG_PAL:
    case VI_EURGB60:
    default:
        FontEncode = OS_FONT_ENCODE_ANSI;
    }

    ParseString = (ParseStringCallback)ParseStringS;
    return FontEncode;
}

#define OSGetFontWidth fn_80132D18

char* OSGetFontWidth(const char* string, s32* width) {
    OSFontHeader* font;
    u16 encode;
    int fontCode;

    encode = inlineGetFontEncode();
    string = ParseString(encode, (char*)string, &font, &fontCode);

    if (width != 0) {
        *width = ((u8*)font + font->widthTable)[fontCode];
    }

    return (char*)string;
}
