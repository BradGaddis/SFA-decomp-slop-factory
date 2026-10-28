#include "types.h"

typedef struct {
    u16 fontType;
    u16 firstChar;
    u16 lastChar;
    u16 invalChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
    u16 cellWidth;
    u16 cellHeight;
    u32 sheetSize;
    u16 sheetFormat;
    u16 sheetColumn;
    u16 sheetRow;
    u16 sheetWidth;
    u16 sheetHeight;
    u16 widthTable;
    u32 sheetImage;
    u32 sheetFullSize;
    u8 c0;
    u8 c1;
    u8 c2;
    u8 c3;
} OSFontHeader;

#define OS_FONT_ENCODE_ANSI 0
#define OS_FONT_ENCODE_SJIS 1
#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_DEBUG 3
#define VI_DEBUG_PAL 4
#define VI_EURGB60 5

volatile u16 __VIRegs[59] : 0xCC002000;
#define VI_DTV_STAT 55
#define OSPhysicalToCached(x) ((u32)(x) + 0x80000000u)

typedef char *(*ParseStringCallback)(u16, char *, OSFontHeader **, int *);

extern u16 lbl_803857B8;
extern ParseStringCallback lbl_803864E8;
extern char *fn_80132214(u16, char *, OSFontHeader **, int *);

static inline u16 OSGetFontEncode(void)
{
    if (lbl_803857B8 != 0xFFFF) {
        return lbl_803857B8;
    }
    switch (*(int *)OSPhysicalToCached(0xCC)) {
    case VI_NTSC:
        lbl_803857B8 = (__VIRegs[VI_DTV_STAT] & 2) ? OS_FONT_ENCODE_SJIS : OS_FONT_ENCODE_ANSI;
        break;
    case VI_PAL:
    case VI_MPAL:
    case VI_DEBUG:
    case VI_DEBUG_PAL:
    case VI_EURGB60:
    default:
        lbl_803857B8 = OS_FONT_ENCODE_ANSI;
        break;
    }
    lbl_803864E8 = fn_80132214;
    return lbl_803857B8;
}

char *fn_80132BA8(const char *string, void **image, s32 *x, s32 *y, s32 *width)
{
    OSFontHeader *font;
    u16 encode;
    int fontCode;
    int sheet;
    int numChars;
    int row;
    int column;

    encode = OSGetFontEncode();
    string = lbl_803864E8(encode, (char *)string, &font, &fontCode);
    sheet = fontCode / (font->sheetColumn * font->sheetRow);
    ((u32 *)image)[0] = (u32)font + font->sheetImage + (font->sheetSize * sheet);
    numChars = fontCode - (sheet * (font->sheetColumn * font->sheetRow));
    row = numChars / font->sheetColumn;
    column = numChars - (row * font->sheetColumn);
    *x = column * font->cellWidth;
    *y = row * font->cellHeight;
    if (width != 0) {
        *width = ((u8 *)font + font->widthTable)[fontCode];
    }
    return (char *)string;
}
