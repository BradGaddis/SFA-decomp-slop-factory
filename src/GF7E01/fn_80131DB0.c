#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"


typedef char* (*ParseStringCallback)(u16, char*, OSFontHeader**, int*);

void Decode(u8* s, u8* d);
int GetFontCode(u16 encode, u16 code);

static inline u32 GetFontSize(u8* buf);
static inline void ReadROM(void* buf, int length, int offset);

static inline u32 GetFontSize(u8* buf) {
    if (buf[0] == 'Y' && buf[1] == 'a' && buf[2] == 'y') {
        return *(u32*)(buf + 0x4);
    }

    return 0;
}

static inline void ReadROM(void* buf, int length, int offset) {
    int len;
    while (length > 0) {
        len = (length <= 0x100) ? length : 0x100;
        length -= len;

        while (!__OSReadROM(buf, len, offset)) {
            ;
        }

        offset += len;
        (u8*)buf += len;
    }
}

 u32 fn_80131DB0(void* img, u16 encode, void* fontData) {
    u32 size;
#ifndef DEBUG
    u32 padding[1];
#endif

    if (encode == OS_FONT_ENCODE_SJIS) {
        ReadROM(img, OS_FONT_ROM_SIZE_SJIS, 0x1AFF00);
    } else {
        ReadROM(img, OS_FONT_ROM_SIZE_ANSI, 0x1FCF00);
    }

    size = GetFontSize(img);
    if (size == 0) {
        return 0;
    }

    Decode(img, fontData);
    if (encode == OS_FONT_ENCODE_SJIS) {
        OSFontHeader* font = (OSFontHeader*)fontData;
        int fontCode;
        u8* imageSrc;
        int sheet;
        int numChars;
        int row;
        int column;
        int x;
        int y;
        u8* src;
        u16 imageT[4] = {0x2ABE, 0x003D, 0x003D, 0x003D};

        fontCode = GetFontCode(encode, 0x54);
        sheet = fontCode / (font->sheetColumn * font->sheetRow);
        numChars = fontCode - (sheet * (font->sheetColumn * font->sheetRow)); 
        row = numChars / font->sheetColumn;
        column = numChars - (row * font->sheetColumn);
        row *= font->cellHeight;
        column *= font->cellWidth;

        imageSrc = (u8*)font + font->sheetImage;
        imageSrc += ((sheet * font->sheetSize) >> 1);

        for (y = 4; y < 8; y++) {
            x = 0;
            src = imageSrc + ((((font->sheetWidth / 8) << 5) / 2) * ((row + y) / 8));
            src += ((column + x) / 8) * 0x10;
            src += ((row + y) % 8) * 2;
            src += ((column + x) % 8) / 4;

            *(u16*)src = imageT[y - 4];
        }
    }

    return size;
}
