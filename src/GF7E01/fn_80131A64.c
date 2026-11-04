/* OSFont.c: shipped SDK source, reproduced as the retail object fn_80131A64.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define GetFontCode fn_80131A64

#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"

static BOOL IsSjisTrailByte(u8 c);
extern u16 HankakuToCode[];
extern u16 Zenkaku2Code[];
static inline BOOL IsSjisTrailByte(u8 c) {
    return (0x40 <= c && c <= 0xFC) && (c != 0x7F);
}


int GetFontCode(u16 encode, u16 code) {
    if (encode == OS_FONT_ENCODE_SJIS) {
        if (code >= 0x20 && code <= 0xDF) {
            return HankakuToCode[code - 0x20];
        }

        if (code > 0x889E && code <= 0x9872) {
            int i = ((code >> 8) - 0x88) * 188;
            int j = (code & 0xFF);

            if (!IsSjisTrailByte(j)) {
                return 0;
            }

            j -= 0x40;
            if (j >= 0x40) {
                j--;
            }

            return (i + j + 0x2BE);
        }

        if (code >= 0x8140 && code < 0x879E) {
            int i  = ((code >> 8) - 0x81) * 188;
            int j = (code & 0xFF);

            if (!IsSjisTrailByte(j)) {
                return 0;
            }

            j -= 0x40;
            if (j >= 0x40) {
                j--;
            }

            return Zenkaku2Code[i + j];
        }
    } else if (code > 0x20 && code <= 0xFF) {
        return code - 0x20;
    }

    return 0;
}
