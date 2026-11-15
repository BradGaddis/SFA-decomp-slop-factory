#include <dolphin.h>
#include <dolphin/os.h>

extern int fn_80131A64(u16 encode, u16 code);

extern u8 *lbl_803864E0;
extern u8 *lbl_803864E4;

static inline BOOL IsSjisLeadByte(u8 c) {
    return (0x81 <= c && c <= 0x9F) || (0xE0 <= c && c <= 0xFC);
}

static inline BOOL IsSjisTrailByte(u8 c) {
    return (0x40 <= c && c <= 0xFC) && (c != 0x7F);
}

char *fn_80132214(u16 encode, const u8 *string, void **pfont, int *pfontCode) {
    void *font;
    u16 code = 0;

    switch (encode) {
    case 0:
        font = lbl_803864E0;
        code = *string;
        if (code != 0) {
            string++;
        }
        break;
    case 1:
        font = lbl_803864E4;
        code = *string;
        if (code == 0) {
            break;
        }
        string++;

        if (IsSjisLeadByte(code) && IsSjisTrailByte(*string)) {
            code = (code << 8 | *string++);
        }
        break;
    }

    *pfont = font;
    *pfontCode = fn_80131A64(encode, code);

    return (char *)string;
}
