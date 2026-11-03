#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"

extern const char* English;
extern const char* const Europe[6];
extern const char* Japanese;

 void fn_8013F7AC(void) {
    const char* message;
    GXColor bg = {0x00, 0x00, 0x00, 0x00};
    GXColor fg = {0xFF, 0xFF, 0xFF, 0x00};

    if (VIGetTvFormat() == VI_NTSC) {
        if (OSGetFontEncode() == OS_FONT_ENCODE_SJIS) {
            message = Japanese;
        } else {
            message = English;
        }
    } else {
        message = Europe[OSGetLanguage()];
    }

    OSFatal(fg, bg, message);
}
